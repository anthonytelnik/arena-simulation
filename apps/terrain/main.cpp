#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "WebService.h"
#include "Image.h"
#include "IMap.h"

#include <cmath>

using namespace gis;

double longitudeToMercator(double longitude) {
  return (180.0+longitude)/360.0;
}

double latitudeToMercator(double latitude) {
  return (1.0/(2.0*M_PI)*(M_PI-std::log(std::tan(M_PI/4 + latitude*M_PI/180.0/2.0))));
}

int longitudeToTile(double longitude, int zoom) {
  return (int)std::floor(std::pow(2, zoom)*longitudeToMercator(longitude));
}

int latitudeToTile(double latitude, int zoom) {
  return (int)std::floor(std::pow(2, zoom)*latitudeToMercator(latitude));
}

float mercatorToLongitude(float mercator) {
  return 360.0*mercator-180; 
}

float mercatorToLatitude(float mercator) {
  float x = 2.0*(std::atan(std::exp(-2.0*M_PI*mercator + M_PI))-M_PI/4.0);
  return x*180/M_PI;
}

float tileToLongitude(int tile, int zoom) {
  float mercator = 1.0*tile/std::pow(2, zoom);
  return mercatorToLongitude(mercator);
}

float tileToLatitude(int tile, int zoom) {
  float mercator = 1.0*tile/std::pow(2, zoom);
  return mercatorToLatitude(mercator);
}

int main(int argc, char** argv) {
  if (argc < 6) {
    std::cout << "Usage: ./build/bin/terrain <output file prefix> <minLon> <minLat> <maxLon> <maxLat>" << std::endl;
    std::cout << "Example: ./build/bin/terrain data/gis/umn -93.25000 44.96610 -93.22080 44.97887" << std::endl;
    std::cout << "Example: ./build/bin/terrain data/gis/iterlaken 7.80939 46.65674 7.94415 46.70779" << std::endl;
    return 1;
  }

  WebService ws("https://server.arcgisonline.com/arcgis/rest/services/World_Imagery/MapServer/tile/");

  std::string pathPrefix = argv[1];
  double minLon = std::stod(argv[2]);
  double minLat = std::stod(argv[3]);
  double maxLon = std::stod(argv[4]);
  double maxLat = std::stod(argv[5]);

  /*double minLon=-93.25000;
  double minLat=44.96610;
  double maxLon=-93.22080;
  double maxLat=44.97887;

  double newMinLat = minLat + 0.25*(maxLat-minLat);
  double newMaxLat = minLat + 0.60*(maxLat-minLat);
  double newMinLon = minLon + 0.30*(maxLon-minLon);
  double newMaxLon = minLon + 0.65*(maxLon-minLon);
  minLon = newMinLon;
  minLat = newMinLat;
  maxLon = newMaxLon;
  maxLat = newMaxLat;*/

  std::cout << minLon << " " << minLat << " " << maxLon << " " << maxLat << std::endl;

  double minX = longitudeToMercator(minLon);
  double maxX = longitudeToMercator(maxLon);
  double minY = latitudeToMercator(minLat);
  double maxY = latitudeToMercator(maxLat);

  std::cout << mercatorToLatitude(maxY) << std::endl;

  int xZoom = std::log(4.0/std::abs(maxX-minX))/std::log(2.0);
  std::cout << xZoom << std::endl;

  int yZoom = std::log(4.0/std::abs(maxY-minY))/std::log(2.0);

  //std::cout << yZoom << " " << 3.0/std::abs(maxY-minY) << " " << std::log(std::floor(3.0/std::abs(maxY-minY)))/std::log(2.0) << std::endl;

  //std::cout << (int)std::floor(std::pow(2, (int)yZoom))*std::abs(maxY-minY) << std::endl; 

  int zoom = std::min(xZoom, yZoom);

  int minXTile = longitudeToTile(minLon,zoom);
  int maxXTile = longitudeToTile(maxLon,zoom);
  int minYTile = latitudeToTile(minLat,zoom);
  int maxYTile = latitudeToTile(maxLat,zoom);

  int width = (std::abs(maxXTile-minXTile)+1)*256;
  int height = (std::abs(maxYTile-minYTile)+1)*256;

  std::cout << width << "x" << height << std::endl;

  /*std::cout << std::string("") + std::to_string(zoom) + "/" + std::to_string(minYTile) + "/" + std::to_string(minXTile) << std::endl;

  std::string output = ws.get(std::string("") + std::to_string(zoom) + "/" + std::to_string(minYTile) + "/" + std::to_string(minXTile));//"14/5895/3948");
  Image img((unsigned char*)(output.c_str()), output.size());
  img.saveAs("abc1.png");


  std::cout << std::string("") + std::to_string(zoom) + "/" + std::to_string(maxYTile) + "/" + std::to_string(maxXTile) << std::endl;

  output = ws.get(std::string("") + std::to_string(zoom) + "/" + std::to_string(maxYTile) + "/" + std::to_string(maxXTile));//"14/5895/3948");
  Image img2((unsigned char*)(output.c_str()), output.size());
  img2.saveAs("abc2.png");*/

  Image combined(width, height);
  for (int tileX = minXTile; tileX <= maxXTile; tileX++) {
    for (int tileY = maxYTile; tileY <= minYTile; tileY++) {
      std::cout << std::string("") + std::to_string(zoom) + "/" + std::to_string(tileY) + "/" + std::to_string(tileX) << std::endl;
      std::string output = ws.get(std::string("") + std::to_string(zoom) + "/" + std::to_string(tileY) + "/" + std::to_string(tileX));//"14/5895/3948");
      Image img((unsigned char*)(output.c_str()), output.size());
      //img.saveAs(std::string("tile-") + std::to_string(zoom) + "-" + std::to_string(tileY) + "-" + std::to_string(tileX) + ".png");

      int xStart = (tileX-minXTile)*256;
      int yStart = (tileY-maxYTile)*256;

      //std::cout << width << " " << height << " " << xStart << " " << yStart << std::endl;
      for (int x = 0; x < 256; x++) {
        for (int y = 0; y < 256; y++) {
          combined.setPixel(xStart + x, yStart + y, img.getPixel(x, y));
        }
      }

    }
  }

  //combined.saveAs("combined.png");

  float imageMinLon = tileToLongitude(minXTile, zoom);
  float imageMaxLon = tileToLongitude(maxXTile+1, zoom);
  float imageMinLat = tileToLatitude(minYTile+1, zoom);
  float imageMaxLat = tileToLatitude(maxYTile, zoom);
  int newXStart = width*((minLon-imageMinLon)/(imageMaxLon-imageMinLon));
  int newXEnd = width*((maxLon-imageMinLon)/(imageMaxLon-imageMinLon));
  int newYStart = height*(1-(maxLat-imageMinLat)/(imageMaxLat-imageMinLat));
  int newYEnd = height*(1-(minLat-imageMinLat)/(imageMaxLat-imageMinLat));
  std::cout << imageMinLat << " " << imageMaxLat << " " << newYStart << " " << newYEnd << std::endl;
  std::cout << imageMinLon << " " << imageMaxLon << " " << newXStart << " " << newXEnd << std::endl;

  int finalWidth = newXEnd-newXStart;
  int finalHeight = newYEnd-newYStart;

  Image final(finalWidth, finalHeight);
  for (int x = 0; x < finalWidth; x++) {
      for (int y = 0; y < finalHeight; y++) {
        final.setPixel(x, y, combined.getPixel(x+newXStart, y+newYStart));
      }
  }
  final.saveAs(pathPrefix + "-sat.png");

  /*Image final(width, height);
  for (int tileX = minXTile; tileX <= maxXTile; tileX++) {
    for (int tileY = maxYTile; tileY <= minYTile; tileY++) {
      std::cout << std::string("") + std::to_string(zoom) + "/" + std::to_string(tileY) + "/" + std::to_string(tileX) << std::endl;
      //output = ws.get(std::string("") + std::to_string(zoom) + "/" + std::to_string(tileY) + "/" + std::to_string(tileX));//"14/5895/3948");
      //Image img((unsigned char*)(output.c_str()), output.size());
      //img.saveAs(std::string("tile-") + std::to_string(zoom) + "-" + std::to_string(tileY) + "-" + std::to_string(tileX) + ".png");

      int xStart = (tileX-minXTile)*256;
      int yStart = (tileY-maxYTile)*256;

      //std::cout << width << " " << height << " " << xStart << " " << yStart << std::endl;
      for (int x = 0; x < 256; x++) {
        for (int y = 0; y < 256; y++) {
          //combined.setPixel(xStart + x, yStart + y, img.getPixel(x, y));
        }
      }

      //combined.saveAs("combined.png");
    }
  }*/

  //std::cout << ws.get("14/5895/3948") << std::endl;

  return 0;
}
