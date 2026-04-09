/**
* @file BuildingCounter.h
 *
 * @author Anik Momtaz
 *
 * Building counter visitor.
 */

#pragma once

#include "TileVisitor.h"

class TileBuilding;

/**
 * Visitor that counts buildings
 */
class BuildingCounter : public TileVisitor
{
private:
    /// Buildings counter
    int mNumBuildings = 0;

public:
    /**
     * Get the number of buildings
     * @return Number of buildings
     */
    int GetNumBuildings() const { return mNumBuildings; }

    /**
     * Visit a TileBuilding object
     * @param building Building we are visiting
     */
    void VisitBuilding(TileBuilding* building) override { mNumBuildings++; }
};
