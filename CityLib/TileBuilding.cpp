/**
* @file TileBuilding.cpp
 *
 * @author Anik Momtaz
 *
 */

#include "pch.h"

#include <sstream>
#include <iostream>
#include "TileBuilding.h"
#include "City.h"
#include "MemberReport.h"

/// Number of low/high images
const int BuildingPowerNumImages = 6;

TileBuilding::TileBuilding(City *city) : Tile(city)
{
}

void TileBuilding::SetImage(const std::wstring& file)
{
    if(!file.empty() && mBuildingImageFile.empty())
    {
        mBuildingImageFile = file;
    }

    Tile::SetImage(file);
}

wxXmlNode* TileBuilding::XmlSave(wxXmlNode* node)
{
    auto itemNode = Tile::XmlSave(node);

    itemNode->AddAttribute(L"type", L"building");
    itemNode->AddAttribute(L"file", mBuildingImageFile);

    return itemNode;
}

void TileBuilding::XmlLoad(wxXmlNode* node)
{
    Tile::XmlLoad(node);
    SetImage(node->GetAttribute(L"file").ToStdWstring());
}

void TileBuilding::Report(std::shared_ptr<MemberReport> report)
{
    std::wstringstream str;
    str << L"Building - " << GetFile();
    report->SetReport(str.str());
}

/** Get base image name without extension
 * @param file File name
 * @return Base name */
static std::wstring BaseName(const std::wstring& file)
{
    auto pos = file.rfind(L".png");
    if(pos == std::wstring::npos)
    {
        return file;
    }
    return file.substr(0, pos);
}

void TileBuilding::SetNeedsPower()
{
    if(mState != State::Normal)
    {
        return;
    }

    mState = State::LowPower;
    auto base = BaseName(mBuildingImageFile);
    SetImage(base + L"_low1.png");
}

void TileBuilding::DistributePower()
{
    if(mState != State::LowPower)
    {
        return;
    }

    mState = State::HighPower;
    auto base = BaseName(mBuildingImageFile);
    SetImage(base + L"_high1.png");
}

void TileBuilding::Reset()
{
    if(mState != State::HighPower)
    {
        return;
    }

    mState = State::Normal;
    SetImage(mBuildingImageFile);
}
