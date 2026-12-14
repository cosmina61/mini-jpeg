#pragma once

#include <array>
#include <cstddef>
#include <vector>

namespace mjpeg{

struct Plane //plane=one channel of the image stored as a 2d grid of numbers
    {
        int width=0;
        int height=0;
        std::vector<float> data; //list that manages its own memory


        Plane()=default;

        //constructor
        Plane(int w, int h):width(w),height(h),data(static_cast<std::size_t>(w)*h,0.0f){}

        
        float& at(int x,int y)
        {
            return data[static_cast<std::size_t>(y)*width+x];

        }
        float at(int x,int y) const{
            return data[static_cast<std::size_t>(y)*width+x];
        }
    };


using Block=std::array<float,64>;

Plane pad_to_multiple(const Plane& src,int multiple);

Plane subsample_420(const Plane& src);

Plane upsample_420(const Plane& src, int out_width, int out_height);

std::vector<Block> split_into_blocks(const Plane& src);

}