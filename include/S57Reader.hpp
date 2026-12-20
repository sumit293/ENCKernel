#pragma once 

#include<iostream>
#include<string>
#include<gdal_priv.h>
#include<ogrsf_frmts.h>

class S57Reader
{
private:
	GDALDataset* dataset = nullptr;
public:
	S57Reader();
	~S57Reader();

	bool open(const std::string& filepath);

	void close();
	void printLayers();
	void printFeatures(const std::string& layerName);
	S57Reader(const S57Reader&) = delete;
	S57Reader& operator=(const S57Reader&) = delete;
};

