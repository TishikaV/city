/**
* @file TileBuilding.h
*
* @author Anik Momtaz
*
*  Class that implements a Building tile
*/

#pragma once

#include "Tile.h"
#include "TileVisitor.h"

/** A Building tile */
class TileBuilding : public Tile
{
private:
    /// The original building image file (e.g., house.png)
    std::wstring mBuildingImageFile;

    /// Building power state
    enum class State { Normal, LowPower, HighPower };

    /// Current state
    State mState = State::Normal;

public:
    /** Constructor
     * @param city The city this is a member of */
    TileBuilding(City *city);

    TileBuilding() = delete;
    TileBuilding(const TileBuilding &) = delete;

    /** Save this item to an XML node
     * @param node The node we are going to be a child of
     * @return Allocated node */
    wxXmlNode* XmlSave(wxXmlNode* node) override;

    /** Load this item from an XML node
     * @param node The node we are loading the item from */
    void XmlLoad(wxXmlNode* node) override;

    /** Generate a report for this tile
     * @param report Member report object */
    void Report(std::shared_ptr<MemberReport> report) override;

    /** Set image for this tile
     * @param file Image file */
    void SetImage(const std::wstring& file) override;

    /** Accept a visitor
     * @param visitor The visitor we accept */
    void Accept(TileVisitor* visitor) override { visitor->VisitBuilding(this); }

    /** Set the building to low power state */
    void SetNeedsPower();

    /** Distribute power to low power state buildings */
    void DistributePower();

    /** Reset back to normal building state */
    void Reset();

    /** Is the building in normal state?
     * @return true if normal */
    bool IsNormal() const { return mState == State::Normal; }

    /** Is the building in low power state?
     * @return true if low power */
    bool IsLowPower() const { return mState == State::LowPower; }

    /** Is the building in high power state?
     * @return true if high power */
    bool IsHighPower() const { return mState == State::HighPower; }
};
