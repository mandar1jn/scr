#include "tfbSpyroTag.h"

#define DATA_REGION_COUNT 2

const DataRegion tfbSpyroTag::_dataRegions[DATA_REGION_COUNT];
const DataRegionDef tfbSpyroTag::_dataRegionDefs[DATA_REGION_COUNT] = {
    {
        4, 3
    }, 
    {
        1, 3
    }
};

int tfbSpyroTag::getDataRegionCount()
{
    return DATA_REGION_COUNT;
}
