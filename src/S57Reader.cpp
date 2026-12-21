
#include "S57Reader.hpp"

// ====================================================
// CONSTRUCTOR
// ====================================================

S57Reader::S57Reader()
{
    // Registers all available GDAL drivers.
    // Examples: S57, GeoJSON, Shapefile, GeoTIFF.
    //
    // Arguments: None
    // Return type: void
    //
    // This prepares GDAL to recognize supported formats.
    // It does not open any chart.
    GDALAllRegister();
}


// ====================================================
// DESTRUCTOR
// ====================================================

S57Reader::~S57Reader()
{
    // Automatically release the dataset when
    // the S57Reader object goes out of scope.
    close();
}


// ====================================================
// OPEN ENC CHART
// ====================================================

bool S57Reader::open(const std::string& filepath)
{
    // Close any previously opened dataset.
    // Prevents resource leaks when opening another chart.
    close();


    // Array of allowed GDAL driver names.
    //
    // "S57"   : Only allow the S-57 driver.
    // nullptr : Marks the end of the array.
    //
    // GDAL expects a null-terminated list of strings.

    const char* allowedDrivers[] = {
        "S57",
        nullptr
    };


    // GDALOpenEx() opens a geographical dataset.
    //
    // It returns GDALDatasetH, an opaque dataset handle.
    //
    // static_cast converts the returned handle into
    // a GDALDataset pointer so we can access its
    // C++ member functions.

    dataset = static_cast<GDALDataset*>(

        GDALOpenEx(

            // ARGUMENT 1: File location
            //
            // GDAL expects a const char*.
            // c_str() provides a C-style string.
            filepath.c_str(),


            // ARGUMENT 2: Opening flags
            //
            // GDAL_OF_VECTOR:
            // Open a vector dataset containing
            // points, lines and polygons.
            //
            // GDAL_OF_READONLY:
            // Open without modification access.
            //
            // | is the bitwise OR operator.
            GDAL_OF_VECTOR | GDAL_OF_READONLY,


            // ARGUMENT 3: Allowed drivers
            //
            // Restricts GDAL to the S-57 driver.
            allowedDrivers,


            // ARGUMENT 4: Open options
            //
            // nullptr means use default driver options.
            nullptr,


            // ARGUMENT 5: Sibling files
            //
            // nullptr means no explicit sibling file
            // list is provided.
            // GDAL performs its normal file discovery.
            nullptr
        )
        );


    // Check whether GDAL successfully opened the file.
    //
    // !dataset is equivalent to dataset == nullptr.

    if (!dataset)
    {
        // cerr prints an error message.
        std::cerr << "Failed to open dataset: "
            << filepath << std::endl;

        return false;
    }


    // If the dataset pointer is valid,
    // the chart has been successfully opened.

    std::cout << "Successfully opened dataset: "
        << filepath << std::endl;

    return true;
}


// ====================================================
// CLOSE ENC CHART
// ====================================================

void S57Reader::close()
{
    // Check whether a dataset is currently opened.

    if (dataset)
    {
        // GDALClose() releases the dataset and its
        // associated resources.
        //
        // Argument: Dataset pointer.
        //
        // We use GDALClose instead of delete because
        // the resource is managed through GDAL's API.

        GDALClose(dataset);


        // The previous pointer is no longer valid.
        //
        // Set it to nullptr to prevent accidental
        // access and repeated closing.

        dataset = nullptr;
    }
}


// ====================================================
// PRINT ALL AVAILABLE LAYERS
// ====================================================

void S57Reader::printLayers()
{
    // If no dataset is opened, exit the function.

    if (!dataset)
        return;


    // GetLayerCount()
    //
    // Arguments: None
    // Returns: Number of layers in the dataset.
    //
    // Example: CBLSUB, DEPARE, SOUNDG, WRECKS.

    int layerCount = dataset->GetLayerCount();


    std::cout << "Total Layers: "
        << layerCount << "\n\n";


    // Traverse every available layer.
    //
    // Layer indexing starts from zero.

    for (int i = 0; i < layerCount; i++)
    {
        // GetLayer()
        //
        // Argument: Index of the required layer.
        // Returns: OGRLayer pointer.
        //
        // OGRLayer represents a collection of
        // geographical features.
        //
        // The dataset owns this layer.
        // We must not manually delete it.

        OGRLayer* layer = dataset->GetLayer(i);


        // If the layer pointer is invalid,
        // skip this iteration.

        if (!layer)
            continue;


        // GetName()
        //
        // Arguments: None
        // Returns: Name of the layer.
        //
        // Example: "CBLSUB".
        //
        //
        // GetFeatureCount()
        //
        // Optional argument: Force-count flag.
        // Default: TRUE.
        //
        // Returns: Number of features in the layer,
        // or -1 if the count is unavailable.

        std::cout << "Layer: "
            << layer->GetName()
            << " | Features: "
            << layer->GetFeatureCount()
            << '\n';
    }
}


// ====================================================
// PRINT INDIVIDUAL FEATURES FROM A LAYER
// ====================================================

void S57Reader::printFeatures(
    const std::string& layerName)
{
    // Make sure a dataset is currently opened.

    if (!dataset)
        return;


    // GetLayerByName()
    //
    // Argument: Layer name as a C-style string.
    // Returns: OGRLayer pointer.
    //
    // Example: GetLayerByName("CBLSUB");
    //
    // Returns nullptr if the layer is not found.

    OGRLayer* layer =
        dataset->GetLayerByName(layerName.c_str());


    // Check whether the requested layer exists.

    if (!layer)
    {
        std::cerr << "Layer not found: "
            << layerName << '\n';

        return;
    }


    // ResetReading()
    //
    // Arguments: None
    // Return type: void
    //
    // Resets the sequential reading cursor.
    // Ensures reading starts from the beginning.

    layer->ResetReading();


    // Pointer used to hold one feature at a time.
    //
    // OGRFeature represents an individual
    // geographical object with attributes and
    // possibly geometry.

    OGRFeature* feature = nullptr;


    // GetNextFeature()
    //
    // Arguments: None
    // Returns: Pointer to the next feature.
    //
    // Returns nullptr when no more features remain.
    //
    // This while loop:
    // 1. Retrieves the next feature.
    // 2. Assigns it to the feature pointer.
    // 3. Checks whether the pointer is valid.
    // 4. Executes the loop if valid.

    while ((feature = layer->GetNextFeature()) != nullptr)
    {
        // GetFID()
        //
        // Arguments: None
        // Returns: Feature identifier.
        //
        // The identifier is not necessarily
        // the same as an array index.

        std::cout << "Feature ID: "
            << feature->GetFID()
            << '\n';


        // GetGeometryRef()
        //
        // Arguments: None
        // Returns: OGRGeometry pointer.
        //
        // Provides access to the feature's geometry.
        //
        // Possible geometries:
        // Point, LineString, Polygon, MultiPoint, etc.
        //
        // This is a borrowed pointer.
        // The feature owns the geometry.
        // Do not manually delete it.

        OGRGeometry* geometry =
            feature->GetGeometryRef();


        // Some features may not contain geometry.
        // Check the pointer before accessing it.

        if (geometry)
        {
            // getGeometryName()
            //
            // Arguments: None
            // Returns: Geometry type name.
            //
            // Example: "LINESTRING", "POINT",
            // "POLYGON" or "MULTIPOINT".

            std::cout << "Geometry: "
                << geometry->getGeometryName()
                << '\n';
        }


        std::cout << "------------------\n";


        // DestroyFeature()
        //
        // Argument: Feature pointer.
        //
        // Features returned by GetNextFeature()
        // must be released by the caller.
        //
        // Destroying the feature also releases
        // its owned geometry and attributes.
        //
        // Never access feature or geometry
        // after this function is called.

        OGRFeature::DestroyFeature(feature);
    }
}
