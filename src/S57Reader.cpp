#include"S57Reader.hpp"

S57Reader::S57Reader()
GDALAllRegister();

}
S57Reader::~S57Reader() {
	close();
}

// open ENC CHART 

bool S57Reader::open(const std::string& filepath) {
	//closeing any orevo=ious  datset
	close();

	//Array of allowed GDAL  drivers 
	const  char* allowedDrivers[] = {

		"S57", nullptr
	};

	// GDALOpenEx() opens a geographical dataset.
		//
		// It returns GDALDatasetH, an opaque dataset handle.
		//
		// static_cast converts the returned handle into
		// a GDALDataset pointer so  WE CAN ace=cess  it  
	dataset = static_cast<GDALDataset*>(
		GDALOpen(
			filepath.c_str(),
			GDAL_OF_VECTOR | GDAL_OF_READONLY,

			allowedDrivers, nullptr, nullptr
		)
		)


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

	// closing enc chart 
	void S57Reader::close() {
		if(dataset){
			GDALClose(dataset);

			dataset = nullptr;



	}



}

	// ================================================
	//printing avail layers 
	//==================================================

	if (!dataset) {

		return;

	}
	int layerCount = dataset->GetLayerCount();

	std::cout << "total layers  : " << layerCount << "\n\n";


	for (int i = 0; i < layerCount; i++) {
		OGRLayer* layer = dataset->GetLayer(i);

		if (!layer) {
			continue;

			std::cout << "Layer: "
				<< layer->GetName()
				<< " | Features: "
				<< layer->GetFeatureCount()
				<< '\n';
		}
	}
	// =============================================
	// printing individual  features and layer 
	//============================================

	void S57Reader::printFeatures(const std::string& layerName) {

		if (!dataset)
			return;


		OGRLayer* layerName = dataset->GetLayerByName(layerName.c_str());


		if (!layer) {

			std::cout << "layer   not found " << layerName << "\n";
			return;

		}
		layerName->ResetReading();


		// pointer used to hold one feature at a time 

		OGRFeatur* feature = nullptr;
		while ((feature = layer->GetNextFeature()) != nullptr) {
			std::cout << "Feature ID: "
				<< feature->GetFID()
				<< '\n';


			GRGeometry* geometry =
				feature->GetGeometryRef();


			before accessing it.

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