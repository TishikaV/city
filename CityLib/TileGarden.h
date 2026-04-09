/**
* @file TileGarden.h
*
* @author Anik Momtaz
* @author Charles B. Owen
*
*  Class that implements a Garden tile
*/

#pragma once

#include "Tile.h"
#include "TileVisitor.h"

/** A Garden tile */
class TileGarden : public Tile
{
public:
    TileGarden(City* city);

    TileGarden() = delete;
    TileGarden(const TileGarden&) = delete;

    wxXmlNode* XmlSave(wxXmlNode* node) override;

    void Report(std::shared_ptr<MemberReport> report) override;

    /// The supported pruning states
    enum class PruningStates { Pruned, Overgrown1, Overgrown2, Overgrown3, Overgrown4 };

    /**
     * Accept a visitor
     * @param visitor The visitor we accept
     */
    void Accept(TileVisitor* visitor) override { visitor->VisitGarden(this); }
};
