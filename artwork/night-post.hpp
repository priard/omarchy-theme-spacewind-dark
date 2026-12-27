#pragma once

// Keep the same architecture and aircraft across the three paintings.
// Coordinates are in original drawing pixels. Each outline is local to
// its reference crop, before the 4x enlargement and final display crop.
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#if CV_VERSION_MAJOR >= 5
#include <opencv2/geometry/2d.hpp>
#endif
#include <algorithm>
#include <string>
#include <vector>

namespace night_post {
using Outline = std::vector<cv::Point>;

struct Detail {
    cv::Mat color;
    cv::Size reference;

    Detail(const std::string &name, int w, int h)
        : color(cv::imread("artwork/details/" + name + ".png")), reference(w, h) {
        if (color.empty()) CV_Error(cv::Error::StsError, "Missing Night Post detail: " + name);
    }

    // Fade only inside the outline. Its edges run through clear sky,
    // fields or foliage, away from the silhouettes being replaced.
    void place(cv::Mat &plate, cv::Rect box, Outline outline, int feather = 7) const {
        const cv::Rect dest(box.tl() * 4, box.size() * 4);
        const auto visible = dest & cv::Rect({}, plate.size());
        CV_Assert(!visible.empty());
        const double sx = double(dest.width) / reference.width;
        const double sy = double(dest.height) / reference.height;
        for (auto &p : outline)
            p = {cvRound(p.x * sx), cvRound(p.y * sy)};

        cv::Mat art, distance, mask(dest.size(), CV_8U, cv::Scalar(0));
        cv::resize(color, art, dest.size(), 0, 0,
                   color.cols > dest.width ? cv::INTER_AREA : cv::INTER_LANCZOS4);
        cv::fillPoly(mask, std::vector<Outline>{outline}, cv::Scalar(255));
        cv::distanceTransform(mask, distance, cv::DIST_L2, 5);
        const float width = feather * std::min(sx, sy);
        for (int y = visible.y; y < visible.br().y; ++y) {
            const auto *d = distance.ptr<float>(y - dest.y);
            const auto *src = art.ptr<cv::Vec3b>(y - dest.y);
            auto *out = plate.ptr<cv::Vec3b>(y);
            for (int x = visible.x; x < visible.br().x; ++x) {
                const int u = x - dest.x;
                if (d[u] == 0) continue;
                if (d[u] >= width) {
                    out[x] = src[u];
                    continue;
                }
                const float t = d[u] / width;
                const float a = t*t*(3 - 2*t);
                for (int c = 0; c < 3; ++c)
                    out[x][c] = cv::saturate_cast<uchar>(out[x][c] + a * (src[u][c] - out[x][c]));
            }
        }
    }
};

inline void finish(cv::Mat &wide, cv::Mat &desk, cv::Mat &tall) {
    // Hub, all five sails, lattice supports and the keeper's house
    // are a single painting. The portrait stops just short of the coat.
    Detail mill("mill", 204, 258);
    const Outline tower{{38,67},{112,15},{168,45},{188,124},{156,169},
                        {149,183},{165,248},{105,252},{11,240},{8,187},{53,156}};
    mill.place(wide, {20,271,204,258}, tower, 11);
    mill.place(desk, {10,500,159,205}, tower, 11);
    // Clearer blue sky in the portrait. Lift the midtones over the
    // rotor, fading to the original ink at the level of the foothills.
    for (int y = 0; y < mill.color.rows; ++y) {
        const double light = std::clamp((.72 - double(y) / mill.color.rows) * 6, 0., 1.);
        if (light == 0) break;
        mill.color.row(y) += cv::Scalar(19, 14, 3) * light;
    }
    mill.place(tall, {-10,885,145,204},
               {{18,49},{100,9},{161,24},{185,60},{195,122},{167,169},{153,190},
                {158,255},{107,257},{5,247},{4,171},{23,136}}, 17);

    const Detail ship("ship", 432, 276);
    const Outline sails{{17,161},{77,96},{151,56},{290,20},{418,25},{416,89},
                        {336,191},{283,219},{276,265},{111,263},{27,231}};
    ship.place(wide, {1100,242,432,276}, sails, 16);
    ship.place(desk, {741,467,307,201}, sails, 16);
    ship.place(tall, {451,678,409,262}, sails, 16);

    // Distant shore first. The nearer farms overlap it at the tree line.
    const Detail harbor("harbor", 486, 166);
    const Outline shore{{8,64},{210,58},{474,61},{478,95},{262,101},{214,129},
                        {45,127},{25,119},{24,101},{9,91}};
    harbor.place(wide, {1066,482,486,166},
                 {{8,57},{479,53},{478,95},{262,101},{208,130},
                  {55,133},{27,119},{29,101},{9,91}});
    harbor.place(desk, {686,665,328,135}, shore, 5);
    harbor.place(tall, {351,1067,291,161},
                 {{9,66},{210,59},{469,65},{478,102},{255,114},{221,129},
                  {38,127},{5,125},{5,98}}, 5);

    const Detail terrace("terrace", 450, 190);
    const Outline farms{{21,26},{84,14},{237,59},{299,62},{366,92},{440,134},
                        {424,165},{323,158},{198,123},{68,94},{22,70}};
    terrace.place(wide, {182,445,450,190}, farms);
    terrace.place(desk, {143,659,290,120},
                  {{21,26},{84,14},{237,59},{299,62},{319,94},{317,151},
                   {198,123},{68,94},{22,70}});
    terrace.place(tall, {37,1063,285,126},
                  {{32,34},{80,32},{174,41},{169,96},{62,105},{30,78}}, 9);

    const Detail east("east", 264, 111);
    const Outline ridge{{27,52},{92,29},{187,21},{260,32},{258,75},
                         {170,79},{32,81}};
    east.place(wide, {1900,455,264,111}, ridge);
    east.place(desk, {1262,658,178,75}, ridge);
    east.place(tall, {759,1070,169,82}, ridge);

    const Detail landing("landing", 254, 110);
    const Outline beach{{49,21},{189,25},{218,66},{194,86},{132,82},{52,65}};
    landing.place(wide, {1840,556,254,110}, beach);
    landing.place(desk, {1213,734,173,74}, beach);
    landing.place(tall, {739,1149,183,78}, beach);

    // Only the two near clusters belong to the cove. Keep the distant
    // roofs, the water between them and the grass in front untouched.
    const Detail cove("cove", 355, 160);
    const Outline farm{{9,47},{91,26},{172,59},{177,104},{14,101}};
    const Outline inn{{195,93},{294,69},{338,94},{326,136},{206,130}};
    for (const auto &group : {farm, inn}) {
        cove.place(wide, {944,547,355,160}, group);
        cove.place(desk, {612,733,224,105}, group);
    }
    cove.place(tall, {352,1164,206,102}, farm);
    cove.place(tall, {337,1174,206,102}, inn);

    const Detail point("point", 254, 128);
    const Outline wall{{22,72},{86,43},{204,38},{242,58},{238,94},
                       {114,102},{29,102}};
    point.place(wide, {1270,575,254,128}, wall);
    point.place(desk, {839,751,162,84}, wall);
    point.place(tall, {528,1206,152,82}, wall);
}
} // namespace night_post
