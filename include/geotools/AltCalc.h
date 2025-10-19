#pragma once
#include <string>
#include <cstdlib>
#include <gdal_priv.h>

namespace geotools
{

class TerrainDatabase
{
public:
    TerrainDatabase(const std::string& pathToDem);
    ~TerrainDatabase();

    // ^^^^ TODO meters?
    double getElevationMeters(const double& lat, const double& lon);

private:
    GDALDataset* mDemDataset = nullptr;
};

} // namespace geotools
