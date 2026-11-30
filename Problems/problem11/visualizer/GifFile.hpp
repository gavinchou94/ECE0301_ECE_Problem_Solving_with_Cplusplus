#ifndef GIFFILE_HPP
#define GIFFILE_HPP

/*
GifFile and Canvas: the drawing and file classes behind Simulator::export_animation.
Provided, do not modify.

Include this header from Simulator.cpp only: gif.h defines its functions in the header,
so a second .cpp file that includes it would define them twice.
*/

#include "gif.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct Color
{
  uint8_t r, g, b;
};
const Color GRASS_A = {198, 224, 180}, GRASS_B = {180, 212, 160};
const Color TOP_BAR = {40, 54, 40}, INK = {255, 255, 255};
const Color ACORN_C = {196, 138, 20}, SQUL_C = {38, 92, 168}, FOX_C = {196, 60, 40};

const int MAX_GIF_GRID = 100, MAX_GIF_DELAY = 6000;

// 3x5 pixel digits, one row per 3 bits, top row first; MINUS is the sign of a negative number
const int DIGITS[10] = {075557, 022222, 071747, 071717, 055711,
                        074717, 074757, 071111, 075757, 075717};
const int MINUS = 000700;

// An RGBA picture that owns its pixels. Every write goes through set(), which ignores
// any pixel outside the picture, so no drawing call can write out of bounds.
class Canvas
{
public:
  Canvas(int w, int h) : width(w), height(h), pixels(std::size_t(w) * h * 4, 255)
  {
  }

  void set(int x, int y, Color c)
  {
    if (x < 0 || x >= width || y < 0 || y >= height)
    {
      return;
    }
    std::size_t i = 4 * (std::size_t(y) * width + x);
    pixels[i] = c.r;
    pixels[i + 1] = c.g;
    pixels[i + 2] = c.b;
  }

  void fill(int x, int y, int w, int h, Color c)
  {
    for (int yy = y; yy < y + h; yy++)
    {
      for (int xx = x; xx < x + w; xx++)
      {
        set(xx, yy, c);
      }
    }
  }

  // draws a number centered at (cx, cy); each font pixel is scale x scale
  void number(int value, int cx, int cy, int scale)
  {
    std::string text = std::to_string(value);
    int x0 = cx - (int(text.size()) * 4 - 1) * scale / 2;
    int y0 = cy - 5 * scale / 2;
    for (std::size_t i = 0; i < text.size(); i++)
    {
      int bits = (text[i] == '-') ? MINUS : DIGITS[text[i] - '0'];
      for (int row = 0; row < 5; row++)
      {
        for (int col = 0; col < 3; col++)
        {
          if (bits >> (14 - (row * 3 + col)) & 1)
          {
            fill(x0 + (int(i) * 4 + col) * scale, y0 + row * scale, scale, scale, INK);
          }
        }
      }
    }
  }

  const uint8_t *data() const
  {
    return pixels.data();
  }

private:
  int width, height;
  std::vector<uint8_t> pixels;
};

// Owns the open GIF file. The destructor closes it, so the file and its buffer are
// released on every path, including when update() throws in the middle of a recording.
class GifFile
{
public:
  GifFile(const std::string &name, int w, int h, int delay) : width(w), height(h)
  {
    open = GifBegin(&writer, name.c_str(), w, h, delay);
  }
  ~GifFile()
  {
    close();
  }
  GifFile(const GifFile &) = delete; // not copyable, like Grid
  GifFile &operator=(const GifFile &) = delete;

  bool is_open() const
  {
    return open;
  }
  bool add_frame(const Canvas &img, int delay)
  {
    return open && GifWriteFrame(&writer, img.data(), width, height, delay);
  }
  bool close()
  {
    bool ok = open && GifEnd(&writer);
    open = false;
    return ok;
  }

private:
  GifWriter writer;
  int width, height;
  bool open;
};

#endif