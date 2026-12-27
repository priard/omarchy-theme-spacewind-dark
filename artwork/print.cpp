// Assemble high-resolution landscape plates and export each frame from RGB.
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <webp/encode.h>
#include "night-post.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace cv;
using std::string;
namespace fs = std::filesystem;

Mat read(const string &path) {
    Mat image = imread(path, IMREAD_COLOR);
    if (image.empty()) throw std::runtime_error("Cannot load " + path);
    return image;
}

Mat enlargement(const string &name, const string &collection, const string &suffix) {
    Mat paper = read("artwork/" + collection + "/" + name + ".png");
    Mat image = read("build/scale/cels/" + name + suffix + ".png");
    CV_Assert(image.size() == paper.size() * 4);
    // Keep fine original brush marks alongside the reconstructed edges.
    resize(paper, paper, image.size(), 0, 0, INTER_CUBIC);
    addWeighted(image, .88, paper, .12, 0., image);
    return image;
}

// Use the largest exact integer crop. All desktop sizes come from the same
// print, including the 43:18 and 12:5 panels commonly sold as ultrawide.
Mat frame(const Mat &print, Size target, double topFraction) {
    int divisor = std::gcd(target.width, target.height);
    int w = target.width/divisor, h = target.height/divisor;
    int units = std::min(print.cols/w, print.rows/h);
    CV_Assert(units >= divisor);
    w *= units;
    h *= units;
    const int top = cvRound((print.rows - h) * topFraction);
    Mat crop = print(Rect((print.cols - w) / 2, top, w, h));
    Mat image;
    // Prefilter large reductions before the final high-quality sampling.
    if (w >= 2*target.width) resize(crop, crop, target*2, 0, 0, INTER_AREA);
    resize(crop, image, target, 0, 0, INTER_LANCZOS4);
    return image;
}

void encode(const Mat &image, const fs::path &path, bool lossless) {
    fs::create_directories(path.parent_path());
    WebPConfig config;
    WebPPicture pic;
    WebPMemoryWriter writer;
    CV_Assert(WebPConfigInit(&config) && WebPPictureInit(&pic));
    // Keep fine ink and warm window edges out of chroma subsampling.
    config.lossless = lossless;
    config.quality = 96;
    config.use_sharp_yuv = 1;
    config.thread_level = 1;
    config.method = lossless ? 2 : 4;
    pic.width = image.cols;
    pic.height = image.rows;
    pic.use_argb = 1;
    WebPMemoryWriterInit(&writer);
    pic.writer = WebPMemoryWrite;
    pic.custom_ptr = &writer;
    CV_Assert(WebPPictureImportBGR(&pic, image.data, image.step));
    CV_Assert(WebPEncode(&config, &pic));
    WebPPictureFree(&pic);
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(writer.mem), writer.size);
    out.close();
    WebPMemoryWriterClear(&writer);
    if (!out) throw std::runtime_error("Cannot save " + path.string());
}

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    setNumThreads(4);
    const string name = argv[1], mode = argv[2];
    const int scene = name.at(0) - '0';
    if (scene < 1 || scene > 3) return 2;
    Mat wide = enlargement(name, "masters", "");
    CV_Assert(wide.size() == Size(8688,2896));
    Mat standard = enlargement(name, "academy", "-academy");
    Mat tall = enlargement(name, "portraits", "-portrait");
    if (scene == 1) night_post::finish(wide, standard, tall);
    std::ifstream frames("artwork/frames.tsv");
    if (!frames) return 1;
    string line, group, dimensions;
    while (std::getline(frames, line)) {
        std::istringstream sizes(line);
        sizes >> group;
        bool first = true;
        while (sizes >> dimensions) {
            if (first || mode == "--all") {
                int width, height;
                CV_Assert(std::sscanf(dimensions.c_str(), "%dx%d", &width, &height) == 2);
                // Keep the original continuous-tone export for this exact
                // panel. The separate Bayer pass never resizes its input.
                fs::path folder = fs::path("build/continuous") / dimensions;
                // Keep the crescent in the wide sky and the boots and landing gear
                // inside the lower edge when cropping the desktop paintings.
                const bool panorama = width > height*2;
                const Mat &print = panorama ? wide : width < height ? tall : standard;
                double anchor = .5;
                if (scene == 1) anchor = panorama ? .34 : .72;
                if (!panorama && width > height && scene == 2) anchor = .62;
                auto image = frame(print, {width, height}, anchor);
                encode(image, folder / (name + ".webp"), scene == 1);
                std::cout << name << ' ' << dimensions << std::endl;
            }
            first = false;
        }
    }
}
