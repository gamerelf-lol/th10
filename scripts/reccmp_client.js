const RECCMP_SAVED_SETTINGS = "reccmpServerSavedSettings"

const sse = new EventSource("/sse");

sse.addEventListener("open", function()
{
    console.log("connected to SSE");
});

sse.addEventListener("error", function(e)
{
    console.log(e);
});

sse.addEventListener("refresh", function(e)
{
    console.log("server sent refresh");
    location.reload();
});

let savedSettings = null;
let reccmpProvider = null;
let originalUpdateResults = null;

function saveSettings()
{
    if (savedSettings == null)
    {
        return;
    }

    savedSettings.scrollY = window.scrollY;
    savedSettings.searchText = reccmpProvider.reccmp.state.query ?? "";
    savedSettings.hidePerfect = reccmpProvider.reccmp.state.hidePerfect ?? false;
    savedSettings.hideStub = reccmpProvider.reccmp.state.hideStub ?? false;
    savedSettings.expanded = reccmpProvider.reccmp.state.expanded;

    localStorage.setItem(RECCMP_SAVED_SETTINGS, JSON.stringify(savedSettings));
}

function myUpdateResults(...args)
{
    originalUpdateResults.apply(this, args);

    saveSettings();
}

function initSettings()
{
    try
    {
        savedSettings = JSON.parse(localStorage.getItem(RECCMP_SAVED_SETTINGS));
    }
    catch
    {
        console.warn("Error loading settings, using defaults.");
        savedSettings = null;
    }

    if (savedSettings != null)
    {
        window.scrollTo(0, savedSettings.scrollY);
        reccmpProvider.reccmp.state.hidePerfect = savedSettings.hidePerfect;
        reccmpProvider.reccmp.state.hideStub = savedSettings.hideStub;
        reccmpProvider.reccmp.state.query = savedSettings.searchText;
        reccmpProvider.reccmp.state.expanded = savedSettings.expanded;
    }
    else
    {
        savedSettings = {
            scrollY: 0,
            hidePerfect: false,
            hideStub: false,
            searchText: "",
            expanded: {}
        };
    }

    reccmpProvider.addEventListener("toggleExpanded", function()
    {
        saveSettings();
    });
    reccmpProvider.reccmp.updateResults();
    reccmpProvider.callListeners();
}

function initEventHandlers()
{
    originalUpdateResults = reccmpProvider.reccmp.updateResults;
    reccmpProvider.reccmp.updateResults = myUpdateResults;
}

function initReccmpState()
{
    reccmpProvider = document.querySelector("reccmp-provider");
}

window.addEventListener("load", function()
{
    initReccmpState();
    initEventHandlers();
    initSettings();
});

