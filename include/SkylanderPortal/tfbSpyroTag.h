#pragma once

class DataRegion {
  public:
    unsigned int blockBase;
    unsigned int blockBaseRaw;
    unsigned int magicMomentBlockCount;
    unsigned int magicMomentBlockCountRaw;
    unsigned int remainingBlockCount;
    unsigned int remainingBlockCountRaw;
};

class DataRegionDef {
  public:
    unsigned int magicMomentBlockSize;
    unsigned int remainingDataBlockSize;
};

class tfbSpyroTag {
  public:
    int getDataRegionCount();

  private:
    static tfbSpyroTag* _spyroTags[];
    static DataRegion _dataRegions[];
    static const DataRegionDef _dataRegionDefs[];
};
