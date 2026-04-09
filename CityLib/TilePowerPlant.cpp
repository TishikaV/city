/**
 * @file TilePowerPlant.cpp
 *
 * @author Anik Momtaz
 */

#include "pch.h"

#include <sstream>

#include "TilePowerPlant.h"
#include "City.h"
#include "MemberReport.h"
#include "TileBuilding.h"
#include "TileVisitor.h"

/// Number of Power Plant construction images
const int PlantConstructionNumImages = 14;

/// Power Plant construction images
const std::wstring PlantConstructionImages[PlantConstructionNumImages] = {
    L"plantbuild1.png", L"plantbuild2.png", L"plantbuild3.png", L"plantbuild4.png",
    L"plantbuild5.png", L"plantbuild6.png", L"plantbuild7.png", L"plantbuild8.png",
    L"plantbuild9.png", L"plantbuild10.png", L"plantbuild11.png", L"plantbuild12.png",
    L"plantbuild13.png", L"plantbuild14.png"
};

/// Number of Power Plant active images
const int PlantActiveNumImages = 6;

/// Power Plant active images
const std::wstring PlantActiveImages[PlantActiveNumImages] = {
    L"plantactive1.png", L"plantactive2.png", L"plantactive3.png",
    L"plantactive4.png", L"plantactive5.png", L"plantactive6.png"
};

/// Visitor that distributes power to low power buildings
class DistributePowerVisitor : public TileVisitor
{
public:
    /** Visit a building
     * @param building Building we are visiting */
    void VisitBuilding(TileBuilding* building) override
    {
        building->DistributePower();
    }
};

/// Visitor that resets buildings to normal power
class ResetPowerVisitor : public TileVisitor
{
public:
    /** Visit a building
     * @param building Building we are visiting */
    void VisitBuilding(TileBuilding* building) override
    {
        building->Reset();
    }
};

TilePowerPlant::TilePowerPlant(City *city) : Tile(city)
{
    SetImage(PlantConstructionImages[0]);
}

void TilePowerPlant::Update(double elapsed)
{
    Tile::Update(elapsed);

    if(mState == State::Opening)
    {
        mPlantConstructionImageIndex = (mPlantConstructionImageIndex + 1) % PlantConstructionNumImages;
        SetImage(PlantConstructionImages[mPlantConstructionImageIndex]);

        if(mPlantConstructionImageIndex == PlantConstructionNumImages - 1)
        {
            DistributePowerVisitor visitor;
            GetCity()->Accept(&visitor);

            mState = State::Active;
            mPlantActiveImageIndex = 0;
            SetImage(PlantActiveImages[mPlantActiveImageIndex]);
        }
    }
    else if(mState == State::Active)
    {
        mPlantActiveImageIndex = (mPlantActiveImageIndex + 1) % PlantActiveNumImages;
        SetImage(PlantActiveImages[mPlantActiveImageIndex]);
    }
    else if(mState == State::Closing)
    {
        mPlantDeconstructionImageIndex = (mPlantDeconstructionImageIndex + 1) % PlantConstructionNumImages;
        int idx = PlantConstructionNumImages - 1 - mPlantDeconstructionImageIndex;
        SetImage(PlantConstructionImages[idx]);

        if(mPlantDeconstructionImageIndex == PlantConstructionNumImages - 1)
        {
            ResetPowerVisitor visitor;
            GetCity()->Accept(&visitor);

            mState = State::Idle;
            mPlantConstructionImageIndex = 0;
            SetImage(PlantConstructionImages[0]);
        }
    }
}

wxXmlNode* TilePowerPlant::XmlSave(wxXmlNode* node)
{
    auto itemNode = Tile::XmlSave(node);
    itemNode->AddAttribute(L"type", L"power-plant");
    return itemNode;
}

void TilePowerPlant::XmlLoad(wxXmlNode* node)
{
    Tile::XmlLoad(node);
}

void TilePowerPlant::Report(std::shared_ptr<MemberReport> report)
{
    std::wstringstream str;
    str << L"Building - Power Plant Station";
    report->SetReport(str.str());
}

void TilePowerPlant::StartOpening()
{
    if(mState != State::Idle)
    {
        return;
    }

    mState = State::Opening;
    mPlantConstructionImageIndex = 0;
    SetImage(PlantConstructionImages[mPlantConstructionImageIndex]);
}

void TilePowerPlant::StartClosing()
{
    if(mState != State::Active)
    {
        return;
    }

    mState = State::Closing;
    mPlantDeconstructionImageIndex = 0;
    SetImage(PlantConstructionImages[PlantConstructionNumImages - 1]);
}
