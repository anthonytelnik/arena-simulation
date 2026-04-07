/**
 * @file IMap.h
 *
 * @copyright 2026 3081 Staff, All rights reserved.
 */

#ifndef IMAP_H_
#define IMAP_H_

#include <string>
#include <vector>

namespace gis {

class IGraph {
 public:
  virtual ~IGraph() {}
  virtual const std::string& GetType() const = 0;
  virtual const std::string& GetName() const = 0;
  virtual const std::vector<std::string>& GetNodes() const = 0;
  virtual const float* GetPosition(const std::string& node) const = 0;
  virtual const std::vector<std::string>& GetNeighbors(const std::string& node) const = 0;
};

class IMap {
 public:
  virtual ~IMap() {}
  virtual const std::string& GetSatilitePath() const = 0;
  virtual const std::vector<IGraph*>& GetGraphs() const = 0;
  virtual double GetElevation(float x, float y) const = 0;
};

class TerrainBuilder {
 public:
  virtual ~TerrainBuilder() {}

  virtual IMap* CreateMap(float minLon, float minLat, float maxLon, float maxLat, bool normalize) const;
};

void loadGraphFromFile(const std::string& filename);

}

#endif