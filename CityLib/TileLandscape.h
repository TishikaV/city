/**
* @file TileLandscape.h
*
* @author Anik Momtaz
* @author Charles B. Owen
*
*  Class that implements a Landscape tile
*/

#pragma once

#include "Tile.h"
#include "TileVisitor.h"

/** A Landscape tile */
class TileLandscape : public Tile
{
public:
    TileLandscape(City *city);

    TileLandscape() = delete;
    TileLandscape(const TileLandscape &) = delete;

    wxXmlNode* XmlSave(wxXmlNode* node) override;
    void XmlLoad(wxXmlNode* node) override;

    void Report(std::shared_ptr<MemberReport> report) override;

    void Draw(wxDC* dc) override;

    /**
     * Accept a visitor
     * @param visitor The visitor we accept
     */
    void Accept(TileVisitor* visitor) override { visitor->VisitLandscape(this); }
};
