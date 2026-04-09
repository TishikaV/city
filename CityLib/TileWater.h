/**
* @file TileWater.h
 *
 * @author Anik Momtaz
 * @author Charles Owen
 *
 * A Water tile
 */

#ifndef CITY_TILEWATER_H
#define CITY_TILEWATER_H

#include "Tile.h"
#include "TileVisitor.h"

/** A Water tile */
class TileWater: public Tile {
public:
    TileWater(City* city);

    TileWater() = delete;
    TileWater(const TileWater &) = delete;

    void operator=(const TileWater &) = delete;

    wxXmlNode* XmlSave(wxXmlNode* node) override;

    /**
     * Accept a visitor
     * @param visitor The visitor we accept
     */
    void Accept(TileVisitor* visitor) override { visitor->VisitWater(this); }
};

#endif //CITY_TILEWATER_H
