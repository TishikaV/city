/**
* @file TilePowerPlant.h
 *
 * @author Anik Momtaz
 *
 * Class that implements a power plant tile
 */

#ifndef CITY_TILEPOWERPLANT_H
#define CITY_TILEPOWERPLANT_H

#include "Tile.h"
#include "TileVisitor.h"

/** A Power Plant tile */
class TilePowerPlant : public Tile {
private:
    /// The Power Plant state possibilities
    enum class State {Idle, Opening, Active, Closing};

    /// The current Power Plant state
    State mState = State::Idle;

    /// Animation frame index for construction
    int mPlantConstructionImageIndex = 0;

    /// Animation frame index for active
    int mPlantActiveImageIndex = 0;

    /// Animation frame index for deconstruction
    int mPlantDeconstructionImageIndex = 0;

public:
    /** Constructor
     * @param city The city this is a member of */
    TilePowerPlant(City *city);

    TilePowerPlant() = delete;
    TilePowerPlant(const TilePowerPlant &) = delete;

    void operator=(const TilePowerPlant &) = delete;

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

    /** Update animation
     * @param elapsed Elapsed time in seconds */
    void Update(double elapsed) override;

    /** Accept a visitor
     * @param visitor The visitor we accept */
    void Accept(TileVisitor* visitor) override { visitor->VisitPlant(this); }

    /** Is the plant idle?
     * @return true if idle */
    bool IsIdle() const { return mState == State::Idle; }

    /** Is the plant active?
     * @return true if active */
    bool IsActive() const { return mState == State::Active; }

    /** Start opening sequence */
    void StartOpening();

    /** Start closing sequence */
    void StartClosing();
};

#endif //CITY_TILEPOWERPLANT_H
