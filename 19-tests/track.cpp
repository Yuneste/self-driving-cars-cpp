#include "track.h"
#include <stdexcept>

Track::Track(const std::string& file) : picture(LoadImage(file.c_str())) {
    if (picture.data == nullptr) {
        throw std::runtime_error("can't open the track " + file);
    }
}

Track::~Track() {
    UnloadImage(picture);
}

bool Track::on_road(float x, float y) const {
    if (x < 0 || y < 0 || x >= picture.width || y >= picture.height) {
        return false;
    }
    return GetImageColor(picture, x, y).g < 100;
}
