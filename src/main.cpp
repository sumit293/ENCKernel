#include "S57Reader.hpp"

int main()
{
    S57Reader reader;

    if (!reader.open("charts/chart.000"))
    {
        return -1;
    }

    reader.printLayers();

    reader.printFeatures("CBLSUB");
    reader.printFeatures("DEPARE");
    reader.printFeatures("SOUNDG");
    return 0;
}