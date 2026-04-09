#include <pch.h>

#include "gtest/gtest.h"

#include <City.h>
#include <TileBuilding.h>
#include <TileLandscape.h>
#include <TileGarden.h>
#include <TileWater.h>
#include <TilePowerPlant.h>
#include <TileVisitor.h>

class TestVisitor : public TileVisitor
{
public:
    void VisitBuilding(TileBuilding* build) override { mNumBuildings++; }
    void VisitLandscape(TileLandscape* land) override { mNumLandscapes++; }
    void VisitGarden(TileGarden* garden) override { mNumGardens++; }
    void VisitWater(TileWater* water) override { mNumWaters++; }
    void VisitPlant(TilePowerPlant* plant) override { mNumPlants++; }

    int mNumBuildings = 0;
    int mNumLandscapes = 0;
    int mNumGardens = 0;
    int mNumWaters = 0;
    int mNumPlants = 0;
};

TEST(CityTest, Adjacent)
{
    City city;

    int grid = City::GridSpacing;

    // Add a center tile to test
    auto center = std::make_shared<TileGarden>(&city);
    center->SetLocation(grid * 10, grid * 17);
    city.Add(center);

    // Upper left
    auto ul = std::make_shared<TileGarden>(&city);
    ul->SetLocation(grid * 8, grid * 16);
    city.Add(ul);
    city.SortTiles();

    ASSERT_EQ(ul, city.GetAdjacent(center, -1, -1)) << L"Upper left test";
    ASSERT_EQ(nullptr,city.GetAdjacent(center, 1, -1)) << L"Upper right null test";

    // Upper right
    auto ur = std::make_shared<TileGarden>(&city);
    ur->SetLocation(grid * 12, grid * 16);
    city.Add(ur);

    // Lower left
    auto ll = std::make_shared<TileGarden>(&city);
    ll->SetLocation(grid * 8, grid * 18);
    city.Add(ll);

    // Lower right
    auto lr = std::make_shared<TileGarden>(&city);
    lr->SetLocation(grid * 12, grid * 18);
    city.Add(lr);

    city.SortTiles();

    ASSERT_EQ(ur, city.GetAdjacent(center, 1, -1)) << L"Upper right test";
    ASSERT_EQ(ll, city.GetAdjacent(center, -1, 1)) << L"Lower left test";
    ASSERT_EQ(lr, city.GetAdjacent(center, 1, 1)) << L"Lower right test";
}

TEST(CityTest, VisitorEmpty)
{
    City city;

    TestVisitor visitor;
    city.Accept(&visitor);

    ASSERT_EQ(0, visitor.mNumBuildings);
    ASSERT_EQ(0, visitor.mNumLandscapes);
    ASSERT_EQ(0, visitor.mNumGardens);
    ASSERT_EQ(0, visitor.mNumWaters);
    ASSERT_EQ(0, visitor.mNumPlants);
}

TEST(CityTest, Visitor)
{
    City city;

    auto tile1 = std::make_shared<TileBuilding>(&city);
    auto tile2 = std::make_shared<TileLandscape>(&city);
    auto tile3 = std::make_shared<TileGarden>(&city);
    auto tile4 = std::make_shared<TileWater>(&city);
    auto tile5 = std::make_shared<TilePowerPlant>(&city);

    city.Add(tile1);
    city.Add(tile2);
    city.Add(tile3);
    city.Add(tile4);
    city.Add(tile5);

    TestVisitor visitor;
    city.Accept(&visitor);

    ASSERT_EQ(1, visitor.mNumBuildings);
    ASSERT_EQ(1, visitor.mNumLandscapes);
    ASSERT_EQ(1, visitor.mNumGardens);
    ASSERT_EQ(1, visitor.mNumWaters);
    ASSERT_EQ(1, visitor.mNumPlants);
}
