#include "brightnessAdjustment.h"
#include <cstdio>

std::vector<std::string> listImages(std::string folder)
{
    // Return the paths of all JPEG files in a folder
    std::vector<std::string> images;
    DIR *dir = opendir(folder.c_str());
    if (!dir)
    {
        printf("Cannot open folder %s\n", folder.c_str());
        return images;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr)
    {
        std::string name = entry->d_name;
        size_t dot = name.find_last_of('.');
        if (dot == std::string::npos)
            continue;
        std::string ext = name.substr(dot + 1);
        if (ext == "jpg" || ext == "jpeg")
        {
            images.push_back(name);
        }
    }
    closedir(dir);

    return images;
}

int main(int argc, char *argv[])
{
    std::string folder = "data";

    FreeImage_Initialise();
    std::vector<std::string> images = listImages(folder);
    printf("Found %ld images in %s\n", images.size(), folder.c_str());

    for (const std::string &path : images)
    {
        FREE_IMAGE_FORMAT fif = FreeImage_GetFileType(path.c_str(), 0);
        FIBITMAP *bmp = FreeImage_Load(fif, path.c_str(), 0);
        if (!bmp)
        {
            printf("  %s: failed to load\n", path.c_str());
            continue;
        }

        // TODO: grayscale -> histogram -> brightness adjustment

        FreeImage_Unload(bmp);
    }

    FreeImage_DeInitialise();

    printf("Run completed successfully\n");
    return 0;
}



