/**
 * @file CityView.h
 *
 * @author Anik Momtaz
 * @author Charles B. Owen
 *
 * Class that implements the child window our program draws in.
 *
 * The window is a child of the main frame, which holds this
 * window, the menu bar, and the status bar.
 */

#ifndef CITY_EXAMPLEVIEW_H
#define CITY_EXAMPLEVIEW_H

#include "City.h"

class Tile;

/**
 * View class for our city
 */
class CityView : public wxWindow {
private:
    /** Handle mouse left button down
     * @param event Mouse event */
    void OnLeftDown(wxMouseEvent &event);

    /** Handle mouse left button double click
     * @param event Mouse event */
    void OnLeftDoubleClick(wxMouseEvent &event);

    /** Handle mouse left button up
     * @param event Mouse event */
    void OnLeftUp(wxMouseEvent& event);

    /** Handle mouse move
     * @param event Mouse event */
    void OnMouseMove(wxMouseEvent& event);

    /** Handle paint event
     * @param event Paint event */
    void OnPaint(wxPaintEvent& event);

    /** Handle tile add menu options
     * @param event Menu event */
    void OnAddTileMenuOption(wxCommandEvent& event);

    /** Handle timer events
     * @param event Timer event */
    void OnTimer(wxTimerEvent& event);

    /** Add a tile option to a menu
     * @param mainFrame Main frame
     * @param menu Menu to add to
     * @param id Menu id
     * @param text Text for the menu
     * @param help Help string */
    void AddTileMenuOption(wxFrame* mainFrame, wxMenu* menu, int id, std::wstring text, std::wstring help);

    /** Handle View>City Report
     * @param event Menu event */
    void OnViewCityReport(wxCommandEvent &event);

    /** Update View>City Report
     * @param event Update event */
    void OnUpdateViewCityReport(wxUpdateUIEvent &event);

    /** Handle View>Outlines
     * @param event Menu event */
    void OnViewOutlines(wxCommandEvent &event);

    /** Update View>Outlines
     * @param event Update event */
    void OnUpdateViewOutlines(wxUpdateUIEvent &event);

    /** Handle Buildings>Count
     * @param event Menu event */
    void OnBuildingsCount(wxCommandEvent& event);

    /// The city
    City mCity;

    /// Any item we are currently dragging
    std::shared_ptr<Tile> mGrabbedItem;

    /// The timer that allows for animation
    wxTimer mTimer;

    /// Stopwatch used to measure elapsed time
    wxStopWatch mStopWatch;

    /// The last stopwatch time
    long mTime = 0;

    std::unique_ptr<wxBitmap> mTrashcan; ///< Trashcan image to use
    int mTrashcanTop = 0;           ///< Top line of the trashcan in pixels
    int mTrashcanRight = 0;         ///< Right side of the trashcan in pixels

    bool mReport = false;           ///< Viewing the city report?
    bool mOutlines = false;         ///< Outline the tiles?

public:
    /** Initialize the view
     * @param mainFrame Main frame */
    void Initialize(wxFrame *mainFrame);

    /** Add menus to the menu bar
     * @param mainFrame Main frame
     * @param menuBar Menu bar
     * @param fileMenu File menu
     * @param viewMenu View menu */
    void AddMenus(wxFrame* mainFrame, wxMenuBar* menuBar, wxMenu* fileMenu, wxMenu* viewMenu);

    /** Stop the timer so the window can close */
    void Stop() {mTimer.Stop();}

    /** Save the city
     * @param filename File to save */
    void Save(wxString filename);

    /** Load the city
     * @param filename File to load */
    void Load(wxString filename);
};

#endif //CITY_EXAMPLEVIEW_H
