#include <boost/program_options.hpp>
#include <iostream>

#include "geotools/AltCalc.h"

int main(int argc, char* argv[])
{
    double      lat     = 0;
    double      lon     = 0;
    std::string demPath = "";

    boost::program_options::options_description args_desc("Options");
    // clang-format off
    args_desc.add_options()
        ("help,h", "print usage")
        ("demPath", boost::program_options::value<std::string>(), "path to DEM database file")
        ("lat", boost::program_options::value<double>(), "Latitude to query altitude from")
        ("lon", boost::program_options::value<double>(), "Longitude to query altitude from");
    // clang-format on

    boost::program_options::variables_map vm;
    boost::program_options::store(boost::program_options::parse_command_line(argc, argv, args_desc), vm);
    boost::program_options::notify(vm);

    if (vm.count("help"))
    {
        std::cout << args_desc << std::endl;
        return 0;
    }

    if (vm.count("demPath"))
    {
        demPath = vm["demPath"].as<std::string>();
    }

    if (vm.count("lat"))
    {
        lat = vm["lat"].as<double>();
    }

    if (vm.count("lon"))
    {
        lon = vm["lon"].as<double>();
    }

    geotools::TerrainDatabase db(demPath);
    std::cout << "Lat: " << lat << ", Lon: " << lon << ", Alt: " << db.getElevationMeters(lat, lon) << std::endl;

    return 0;
}
