#pragma once
#include <raylib.h>
#include <string>

class Track {
public:
    explicit Track(const std::string& file);
    explicit Track(Image drawn) : picture(drawn) {}
    ~Track();
    Track(const Track&) = delete;
    Track& operator=(const Track&) = delete;

    bool on_road(float x, float y) const;

private:
    Image picture;
};
