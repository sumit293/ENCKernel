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

			allowedDrivers,
		)
		)


}