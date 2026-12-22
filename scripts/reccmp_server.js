const http = require('http');
const fs = require('fs');
const child_process = require('child_process');

const PORT = 8000;
const ADDRESS = "127.0.0.1"

const clients = [];

function sendMsg(messageType, data)
{
    let msg = "";

    msg += "event: " + messageType + "\n";

    if (data !== null)
    {
        msg += "data: " + JSON.stringify(data) + "\n";
    }
    else
    {
        msg += "data:\n";
    }

    msg += "\n";
    
    for (const client of clients)
    {
        client.write(msg);
    }
}

function handleSSERequest(req, res)
{
    res.statusCode = 200;
    res.setHeader('Content-Type', 'text/event-stream');
    res.setHeader('Cache-Control', 'no-cache');
    res.setHeader('Connection', 'keep-alive');
    res.flushHeaders();

    res.write("retry: 5000\n\n");

    clients.push(res);

    req.on('close', function()
    {
        const index = clients.indexOf(res);

        if (index !== -1)
        {
            clients.splice(index, 1);
        }

        console.log(`Client disconnected`);
    });

    /* res.end() is not called */
}

function handleRequest(req, res)
{
    if (req.method != 'GET')
    {
        res.statusCode = 405;
        res.setHeader("Content-Type", "text/plain");
        res.end("Method Not Allowed");
        return;
    }

    let found = true;
    let filePath = "";

    if (req.url == '/')
    {
        filePath = "build/reccmp.html";
    }
    else if (req.url == '/script.js')
    {
        filePath = "scripts/reccmp_client.js";
    }
    else if (req.url == "/sse")
    {
        handleSSERequest(req, res);
        return;
    }
    else
    {
        found = false;
    }

    if (found)
    {
        res.statusCode = 200;

        try
        {
            let data = fs.readFileSync(filePath, { encoding: "utf-8", flag: 'r' });

            /* Inject the JavaScript into the HTML code */
            if (req.url == '/')
            {
                data = data.replace("</body>", "<script src=\"script.js\"></script>\n</body>");
            }

            res.write(data);
        }
        catch (e)
        {
            if (e.code == "ENOENT")
            {
                res.statusCode = 404;
            }
            else
            {
                res.statusCode = 500;
            }
        }
    }
    else
    {
        res.statusCode = 404;
    }

    res.end();
}

const server = http.createServer(handleRequest);

server.listen(PORT, ADDRESS, () => {
    console.log(`Server running at http://${ADDRESS}:${PORT}/`);
});

function runChildProcess(command, args, options)
{
    return new Promise(function(resolve, reject)
    {
        const child = child_process.spawn(command, args, options);

        let log = "";

        child.stdout.on('data', (data) => {
            log += data;
        });

        child.stderr.on('data', (data) => {
            log += data;
        });

        child.on('error', reject);

        child.on('close', function(exitCode)
        {
            resolve({
                exitCode,
                log,
            });
        });
    });
}

async function rebuildAndReccmp()
{
    let result;
    
    result = await runChildProcess("cmd", ["/c", ".\\build.bat"], {});
    if (result.exitCode != 0)
    {
        console.log(result.log);
        return -1;
    }

    result = await runChildProcess("reccmp-reccmp", ["--target", "TH10", "--html", "reccmp.html"], { "cwd": "build"});
    if (result.exitCode != 0)
    {
        return -2;
    }

    return 0;
}

const foldersToWatch = ["src", "config"];

let timer = null;
let running = false;
let again = false;

async function onChange()
{
    if (running)
    {
        again = true;
        return;
    }

    running = true;

    do
    {
        again = false;

        let ret = await rebuildAndReccmp();
        if (ret == 0)
        {
            sendMsg("refresh", null);
        }
        else if (ret == -1)
        {
            sendMsg("error", "build");
        }
        else if (ret == -2)
        {
            sendMsg("error", "reccmp");
        }
    } while (again);

    running = false;
}

for (const folder of foldersToWatch)
{
    fs.watch(folder, { recursive: true }, function(eventType, filename)
    {
        console.log(filename);

        clearTimeout(timer);
        timer = setTimeout(onChange, 300);
    });
}