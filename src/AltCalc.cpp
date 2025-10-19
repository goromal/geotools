#include "geotools/AltCalc.h"

namespace geotools
{

TerrainDatabase::TerrainDatabase(const std::string& pathToDem)
{
    std::string expandedPath = pathToDem;
    if (!pathToDem.empty() && pathToDem[0] == '~')
    {
        const char* home = std::getenv("HOME");
        if (home)
        {
            expandedPath = std::string(home) + pathToDem.substr(1);
        }
    }
    mDemDataset = (GDALDataset*)GDALOpen(expandedPath.c_str(), GA_ReadOnly);
    if (!mDemDataset)
    {
        throw std::runtime_error("Failed to open DEM file: " + pathToDem);
    }
}

TerrainDatabase::~TerrainDatabase()
{
    if (mDemDataset)
        GDALClose(mDemDataset);
}

double TerrainDatabase::getElevationMeters(const double& lat, const double& lon)
{
    if (!mDemDataset)
        return 0.0;

    double geoTransform[6];
    mDemDataset->GetGeoTransform(geoTransform);
    auto band = mDemDataset->GetRasterBand(1);

    // Transform lat/lon → pixel
    double invGeoTransform[6];
    (void)GDALInvGeoTransform(geoTransform, invGeoTransform);
    double x     = lon;
    double y     = lat;
    double pixel = invGeoTransform[0] + invGeoTransform[1] * x + invGeoTransform[2] * y;
    double line  = invGeoTransform[3] + invGeoTransform[4] * x + invGeoTransform[5] * y;

    int   px  = static_cast<int>(pixel);
    int   py  = static_cast<int>(line);
    float val = 0;
    (void)band->RasterIO(GF_Read, px, py, 1, 1, &val, 1, 1, GDT_Float32, 0, 0);
    return val;
}

} // namespace geotools
