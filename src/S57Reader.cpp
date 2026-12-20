
#include "S57Reader.hpp"

// Register all available GDAL drivers
S57Reader::S57Reader()
{
    GDALAllRegister();
}

// Release resources
S57Reader::~S57Reader()
{
    close();
}

// Open an S-57 ENC chart
bool S57Reader::open(const std::string& filepath)
{
    close();

    const char* allowedDrivers[] = {
        "S57",
        nullptr
    };

    dataset = static_cast<GDALDataset*>(
        GDALOpenEx(
            filepath.c_str(),
            GDAL_OF_VECTOR | GDAL_OF_READONLY,
            allowedDrivers,
            nullptr,
            nullptr
        )
        );

    if (!dataset)
    {
        std::cerr << "Failed to open dataset: "
            << filepath << std::endl;

        return false;
    }

    std::cout << "Successfully opened dataset: "
        << filepath << std::endl;

    return true;
}

// Close the dataset
void S57Reader::close()
{
    if (dataset)
    {
        GDALClose(dataset);
        dataset = nullptr;
    }
}

// Extract and print all available layers
void S57Reader::printLayers()
{
    if (!dataset)
        return;

    int layerCount = dataset->GetLayerCount();

    std::cout << "Total Layers: "
        << layerCount << "\n\n";

    for (int i = 0; i < layerCount; i++)
    {
        OGRLayer* layer = dataset->GetLayer(i);

        if (!layer)
            continue;

        std::cout << "Layer: "
            << layer->GetName()
            << " | Features: "
            << layer->GetFeatureCount()
            << '\n';
    }
}

// Extract individual features from a layer
void S57Reader::printFeatures(
    const std::string& layerName)
{
    if (!dataset)
        return;

    OGRLayer* layer =
        dataset->GetLayerByName(layerName.c_str());

    if (!layer)
    {
        std::cerr << "Layer not found: "
            << layerName << '\n';

        return;
    }

    layer->ResetReading();

    OGRFeature* feature = nullptr;

    while ((feature = layer->GetNextFeature()) != nullptr)
    {
        std::cout << "Feature ID: "
            << feature->GetFID()
            << '\n';

        OGRGeometry* geometry =
            feature->GetGeometryRef();

        if (geometry)
        {
            std::cout << "Geometry: "
                << geometry->getGeometryName()
                << '\n';
        }

        std::cout << "------------------\n";

        OGRFeature::DestroyFeature(feature);
    }
}
