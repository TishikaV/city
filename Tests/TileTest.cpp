#include <pch.h>

#include "gtest/gtest.h"

#include <City.h>
#include <Tile.h>

class TileMock : public Tile
{
public:
    TileMock(City *city) : Tile(city) {}

    TileMock() = delete;
    TileMock(const TileMock &) = delete;

    ~TileMock() {}

    void Accept(TileVisitor* visitor) override { }
};

TEST(TileTest, Constructor)
{
    City city;
    TileMock tile(&city);
}

TEST(TileTest, Adjacent)
{
    City city;
    int grid = City::GridSpacing;

    auto center = std::make_shared<TileMock>(&city);
    center->SetLocation(grid * 10, grid * 17);
    city.Add(center);

    auto ul = std::make_shared<TileMock>(&city);
    ul->SetLocation(grid * 8, grid * 16);
    city.Add(ul);
    city.SortTiles();

    ASSERT_EQ(ul, center->GetAdjacent(-1, -1)) << L"Upper right null tests";
    ASSERT_EQ(nullptr, center->GetAdjacent(1, -1)) << L"Upper right null test";

    auto ur = std::make_shared<TileMock>(&city);
    ur->SetLocation(grid * 12, grid * 16);
    city.Add(ur);

    auto ll = std::make_shared<TileMock>(&city);
    ll->SetLocation(grid * 8, grid * 18);
    city.Add(ll);

    auto lr = std::make_shared<TileMock>(&city);
    lr->SetLocation(grid * 12, grid * 18);
    city.Add(lr);

    city.SortTiles();

    ASSERT_EQ(ur, center->GetAdjacent(1, -1)) << L"Upper right test";
    ASSERT_EQ(ll, center->GetAdjacent(-1, 1)) << L"Lower left test";
    ASSERT_EQ(lr, center->GetAdjacent(1, 1)) << L"Lower right test";
}

TEST(TileTest, SetLocation)
{
    City city;
    TileMock tile(&city);

    ASSERT_EQ(0, tile.GetX());
    ASSERT_EQ(0, tile.GetY());

    tile.SetLocation(17, 23);
    ASSERT_EQ(17, tile.GetX());
    ASSERT_EQ(23, tile.GetY());
}
