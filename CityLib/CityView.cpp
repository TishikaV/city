/**
 * @file CityView.cpp
 *
 * @author Anik Momtaz
 * @author Charles B. Owen
 */
#include "pch.h"
#include "ids.h"

#include <sstream>
#include <wx/stdpaths.h>
#include <wx/dcbuffer.h>

#include "CityView.h"
#include "TileLandscape.h"
#include "TileGarden.h"
#include "TileBuilding.h"
#include "TileWater.h"
#include "TilePowerPlant.h"
#include "BuildingCounter.h"
#include "TileVisitor.h"

#include "CityReport.h"
#include "MemberReport.h"

/// Initial tile X location
const int InitialX = City::GridSpacing * 5;

/// Initial tile Y location
const int InitialY = City::GridSpacing * 3;

/// Frame duration in milliseconds
const int FrameDuration = 30;

/// Margin of trashcan from side and bottom in pixels
const int TrashcanMargin = 10;

/// Visitor that counts low power buildings
class CountLowPowerVisitor : public TileVisitor
{
public:
    /** Visit a building
     * @param building Building we are visiting */
    void VisitBuilding(TileBuilding* building) override
    {
        if(building->IsLowPower())
        {
            mCount++;
        }
    }

    int mCount = 0; ///< Count of low power buildings
};

/// Visitor that counts high power buildings
class CountHighPowerVisitor : public TileVisitor
{
public:
    /** Visit a building
     * @param building Building we are visiting */
    void VisitBuilding(TileBuilding* building) override
    {
        if(building->IsHighPower())
        {
            mCount++;
        }
    }

    int mCount = 0; ///< Count of high power buildings
};

/// Visitor that marks buildings as needing power
class SetNeedsPowerVisitor : public TileVisitor
{
public:
    /** Visit a building
     * @param building Building we are visiting */
    void VisitBuilding(TileBuilding* building) override
    {
        if(building->IsNormal())
        {
            building->SetNeedsPower();
        }
    }
};

/** Constructor */
void CityView::Initialize(wxFrame* mainFrame)
{
    Create(mainFrame, wxID_ANY);

    wxStandardPaths& standardPaths = wxStandardPaths::Get();
    std::wstring resourcesDir = standardPaths.GetResourcesDir().ToStdWstring();
    mCity.SetImagesDirectory(resourcesDir);

    mTrashcan = std::make_unique<wxBitmap>(mCity.GetImagesDirectory() + L"/trashcan.png", wxBITMAP_TYPE_ANY);

    SetBackgroundStyle(wxBG_STYLE_PAINT);

    Bind(wxEVT_PAINT, &CityView::OnPaint, this);
    Bind(wxEVT_LEFT_DOWN, &CityView::OnLeftDown, this);
    Bind(wxEVT_LEFT_UP, &CityView::OnLeftUp, this);
    Bind(wxEVT_LEFT_DCLICK, &CityView::OnLeftDoubleClick, this);
    Bind(wxEVT_MOTION, &CityView::OnMouseMove, this);
    Bind(wxEVT_TIMER, &CityView::OnTimer, this);

    mTimer.SetOwner(this);
    mTimer.Start(FrameDuration);
    mStopWatch.Start();
}

/** Add menus specific to the view */
void CityView::AddMenus(wxFrame* mainFrame, wxMenuBar *menuBar, wxMenu* fileMenu, wxMenu* viewMenu)
{
    auto landscapingMenu = new wxMenu();
    auto buildingsMenu = new wxMenu();

    viewMenu->Append(IDM_VIEW_OUTLINES, L"&Outlines", L"Enable to disable drawing outlines", wxITEM_CHECK);
    viewMenu->Append(IDM_VIEW_CITYREPORT, L"&City Report", L"Enable or disable city report", wxITEM_CHECK);
    mainFrame->Bind(wxEVT_COMMAND_MENU_SELECTED, &CityView::OnViewOutlines, this, IDM_VIEW_OUTLINES);
    mainFrame->Bind(wxEVT_UPDATE_UI, &CityView::OnUpdateViewOutlines, this, IDM_VIEW_OUTLINES);
    mainFrame->Bind(wxEVT_COMMAND_MENU_SELECTED, &CityView::OnViewCityReport, this, IDM_VIEW_CITYREPORT);
    mainFrame->Bind(wxEVT_UPDATE_UI, &CityView::OnUpdateViewCityReport, this, IDM_VIEW_CITYREPORT);

    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_GRASS, L"&Grass", L"Add a Grass Tile");
    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_TALLGRASS, L"&Tall Grass", L"Add a Tall Grass Tile");
    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_SPARTYSTATUE, L"&Sparty Statue", L"Add a Sparty Status Tile");
    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_TREE, L"Tr&ee", L"Add a Tree Tile");
    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_TREES, L"Tree&s", L"Add a Trees Tile");
    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_BIGTREES, L"&Big Trees", L"Add a Big Trees Tile");
    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_GARDEN, L"G&arden", L"Add a Garden Tile");
    AddTileMenuOption(mainFrame, landscapingMenu, IDM_LANDSCAPING_WATER, L"&Water", L"Add a Water Tile");

    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_FARMHOUSE, L"&Farm House", L"Add a Farm House Tile");
    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_BLACKSMITHSHOP, L"&Blacksmith Shop", L"Add a Blacksmith Shop Tile");
    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_BROWNHOUSE, L"B&rown House", L"Add a Brown House Tile");
    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_YELLOWHOUSE, L"&Yellow House", L"Add a Yellow House Tile");
    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_POWERPLANT, L"&Power Plant", L"Add a Power Plant Tile");
    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_HOSPITAL, L"&Hospital", L"Add a Hospital Tile");
    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_MARKET, L"M&arket", L"Add a Market Tile");
    AddTileMenuOption(mainFrame, buildingsMenu, IDM_BUILDINGS_CONDOS, L"&Condos", L"Add a Condos Tile");

    buildingsMenu->AppendSeparator();
    buildingsMenu->Append(IDM_BUILDINGS_COUNT, L"&Count", L"Count the buildings");
    mainFrame->Bind(wxEVT_COMMAND_MENU_SELECTED, &CityView::OnBuildingsCount, this, IDM_BUILDINGS_COUNT);

    menuBar->Append(landscapingMenu, L"&Landscaping" );
    menuBar->Append(buildingsMenu, L"&Buildings");
}

void CityView::Save(wxString filename)
{
    mCity.Save(filename);
}

void CityView::Load(wxString filename)
{
    mCity.Load(filename);
    Refresh();
}

void CityView::AddTileMenuOption(wxFrame *mainFrame, wxMenu *menu, int id, std::wstring text, std::wstring help)
{
    menu->Append(id, text, help);
    mainFrame->Bind(wxEVT_COMMAND_MENU_SELECTED, &CityView::OnAddTileMenuOption, this, id);
}

void CityView::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);

    wxBrush background(*wxBLACK);
    dc.SetBackground(background);
    dc.Clear();

    auto newTime = mStopWatch.Time();
    auto elapsed = (double)(newTime - mTime) * 0.01;
    mTime = newTime;

    auto rect = GetClientRect();

    mTrashcanTop = rect.GetHeight() - mTrashcan->GetHeight() - TrashcanMargin;
    mTrashcanRight = TrashcanMargin + mTrashcan->GetWidth();

    dc.DrawBitmap(*mTrashcan, TrashcanMargin, mTrashcanTop);

    mCity.Update(elapsed);
    mCity.OnDraw(&dc);

    if(mOutlines)
    {
        for (auto tile : mCity)
        {
            wxPen pen(wxColour(0, 255, 0), 2);
            dc.SetPen(pen);
            tile->DrawBorder(&dc);
        }
    }

    if (mReport)
    {
        auto report = mCity.GenerateCityReport();

        float x = 10;
        float y = 10;
        const float dy = 15;

        wxFont font(wxSize(0, 14),
                    wxFONTFAMILY_SWISS,
                    wxFONTSTYLE_NORMAL,
                    wxFONTWEIGHT_NORMAL);
        dc.SetFont(font);
        dc.SetTextForeground(*wxCYAN);

        dc.DrawText(L"City Report", x, y);
        y += dy;

        for (auto memberReport : *report){
             dc.DrawText(memberReport->Report().c_str(), x, y);
             y += dy;
         }
    }
}

void CityView::OnLeftDown(wxMouseEvent &event)
{
    mGrabbedItem = mCity.HitTest(event.GetX(), event.GetY());
    if (mGrabbedItem != nullptr)
    {
        mCity.MoveToFront(mGrabbedItem);
        Refresh();
    }
}

void CityView::OnLeftUp(wxMouseEvent &event)
{
    OnMouseMove(event);
}

void CityView::OnMouseMove(wxMouseEvent &event)
{
    if (mGrabbedItem != nullptr)
    {
        if (event.LeftIsDown())
        {
            mGrabbedItem->SetLocation(event.GetX(), event.GetY());
        }
        else
        {
            if (event.GetX() < mTrashcanRight && event.GetY() > mTrashcanTop)
            {
                mCity.DeleteItem(mGrabbedItem);
            }
            else
            {
                mGrabbedItem->QuantizeLocation();
            }

            mCity.SortTiles();
            mGrabbedItem = nullptr;
        }

        Refresh();
    }
}

void CityView::OnLeftDoubleClick(wxMouseEvent &event)
{
    auto item = mCity.HitTest(event.GetX(), event.GetY());
    if(item == nullptr)
    {
        return;
    }

    if(auto plant = std::dynamic_pointer_cast<TilePowerPlant>(item))
    {
        if(plant->IsIdle())
        {
            CountLowPowerVisitor visitor;
            mCity.Accept(&visitor);

            if(visitor.mCount > 0)
            {
                plant->StartOpening();
            }
        }
        else if(plant->IsActive())
        {
            plant->StartClosing();
        }

        Refresh();
        return;
    }

    if(auto building = std::dynamic_pointer_cast<TileBuilding>(item))
    {
        if(building->IsNormal())
        {
            building->SetNeedsPower();
        }
        else if(building->IsHighPower())
        {
            building->Reset();
        }

        Refresh();
    }
}

void CityView::OnAddTileMenuOption(wxCommandEvent& event)
{
    std::shared_ptr<Tile> tile;

    switch(event.GetId())
    {
        case IDM_LANDSCAPING_GRASS:
            tile = std::make_shared<TileLandscape>(&mCity);
            tile->SetImage(L"grass.png");
            break;

        case IDM_LANDSCAPING_TALLGRASS:
            tile = std::make_shared<TileLandscape>(&mCity);
            tile->SetImage(L"tallgrass.png");
            break;

        case IDM_LANDSCAPING_SPARTYSTATUE:
            tile = std::make_shared<TileLandscape>(&mCity);
            tile->SetImage(L"sparty.png");
            break;

        case IDM_LANDSCAPING_TREE:
            tile = std::make_shared<TileLandscape>(&mCity);
            tile->SetImage(L"tree.png");
            break;

        case IDM_LANDSCAPING_TREES:
            tile = std::make_shared<TileLandscape>(&mCity);
            tile->SetImage(L"tree2.png");
            break;

        case IDM_LANDSCAPING_BIGTREES:
            tile = std::make_shared<TileLandscape>(&mCity);
            tile->SetImage(L"tree3.png");
            break;

        case IDM_LANDSCAPING_GARDEN:
            tile = std::make_shared<TileGarden>(&mCity);
            break;

        case IDM_LANDSCAPING_WATER:
            tile = std::make_shared<TileWater>(&mCity);
            break;

        case IDM_BUILDINGS_FARMHOUSE:
            tile = std::make_shared<TileBuilding>(&mCity);
            tile->SetImage(L"farm0.png");
            break;

        case IDM_BUILDINGS_BLACKSMITHSHOP:
            tile = std::make_shared<TileBuilding>(&mCity);
            tile->SetImage(L"blacksmith.png");
            break;

        case IDM_BUILDINGS_BROWNHOUSE:
            tile = std::make_shared<TileBuilding>(&mCity);
            tile->SetImage(L"house.png");
            break;

        case IDM_BUILDINGS_YELLOWHOUSE:
            tile = std::make_shared<TileBuilding>(&mCity);
            tile->SetImage(L"yellowhouse.png");
            break;

        case IDM_BUILDINGS_POWERPLANT:
            tile = std::make_shared<TilePowerPlant>(&mCity);
            break;

        case IDM_BUILDINGS_HOSPITAL:
            tile = std::make_shared<TileBuilding>(&mCity);
            tile->SetImage(L"hospital.png");
            break;

        case IDM_BUILDINGS_MARKET:
            tile = std::make_shared<TileBuilding>(&mCity);
            tile->SetImage(L"market.png");
            break;

        case IDM_BUILDINGS_CONDOS:
            tile = std::make_shared<TileBuilding>(&mCity);
            tile->SetImage(L"condos.png");
            break;
    }

    if(tile != nullptr)
    {
        tile->SetLocation(InitialX, InitialY);
        mCity.Add(tile);
        Refresh();
    }
}

void CityView::OnViewOutlines(wxCommandEvent& event)
{
    mOutlines = !mOutlines;
}

void CityView::OnUpdateViewOutlines(wxUpdateUIEvent& event)
{
    event.Check(mOutlines);
}

void CityView::OnViewCityReport(wxCommandEvent& event)
{
    mReport = !mReport;
}

void CityView::OnUpdateViewCityReport(wxUpdateUIEvent& event)
{
    event.Check(mReport);
}

void CityView::OnBuildingsCount(wxCommandEvent& event)
{
    BuildingCounter visitor;
    mCity.Accept(&visitor);
    int cnt = visitor.GetNumBuildings();

    std::wstringstream str;
    str << L"There are " << cnt << L" buildings.";
    wxMessageBox(str.str().c_str(), L"Building Counter");
}

void CityView::OnTimer(wxTimerEvent& event)
{
    Refresh();
}
