#include <iostream>
#include <gdal/ogrsf_frmts.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file.osm>" << std::endl;
        return 1;
    }

    GDALAllRegister();

    char** options = nullptr;
    options = CSLAddNameValue(options, "USE_CUSTOM_INDEXING", "NO");

    GDALDataset* ds = static_cast<GDALDataset*>(
        GDALOpenEx(argv[1], GDAL_OF_VECTOR, nullptr, options, nullptr)
    );

    CSLDestroy(options);

    if (!ds) {
        std::cerr << "Error: cannot open file " << argv[1] << std::endl;
        return 1;
    }

    std::cout << "Opened file: " << argv[1] << std::endl;
    std::cout << "Number of layers: " << ds->GetLayerCount() << std::endl;

    for (int i = 0; i < ds->GetLayerCount(); ++i) {
        OGRLayer* layer = ds->GetLayer(i);
        if (!layer) continue;

        std::cout << "\n=== Layer " << i << ": " << layer->GetName() << " ===" << std::endl;

        layer->ResetReading();

        OGRFeature* feature = nullptr;
        while ((feature = layer->GetNextFeature()) != nullptr) {
            OGRGeometry* geom = feature->GetGeometryRef();

            if (geom) {
                char* wkt = nullptr;
                if (geom->exportToWkt(&wkt) == OGRERR_NONE && wkt != nullptr) {
                    std::cout << wkt << std::endl;
                    CPLFree(wkt);
                } else {
                    std::cout << "[Geometry exists but could not export to WKT]" << std::endl;
                }
            } else {
                std::cout << "[No geometry]" << std::endl;
            }

            OGRFeature::DestroyFeature(feature);
        }
    }

    GDALClose(ds);
    return 0;
}
