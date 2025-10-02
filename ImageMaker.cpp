#include <iostream>
#include <fstream>
#include <filesystem>
using namespace std;

/** 
    * Function to make a ppm image file and then write colors to it
    * 
    * @param fileName     Whatever the file name is, will be passed and opened in the function
    * @param width        Image width
    * @param height       Image height
    * 
    * @pre fileName, width, height  Are all read from stdin
    * @post writes the image save it, closes it and is done
**/
void writePPM(const string& fileName, const int& width, const int& height){
    // File stream
    ofstream outFS;

    outFS.open(fileName);
    // Checking if the file is open, otherwise close
    if (!outFS.is_open()) {
        cerr << "Error opening file: " << fileName << endl;
        return;
    }
    cout << "Writing to: " << filesystem::absolute(fileName) << "\n";

    // Setting ppm parameters 
    outFS << "P3" << endl;
    outFS << width << " " << height << endl;
    outFS << 255 << endl;

    // TODO: Make scalable with larger images
    // Loop to write the color values to the ppm file
    for (int x = 0; x < height; ++x){
        for (int y = 0; y < width; y++){
            int r = x;
            int g = y;
            int b = abs(int(y) - int(x));

            outFS << r << " " << g << " " << b << "  ";            
        }
        outFS << '\n';
    }

    outFS.flush();
    outFS.close();
    cout << "Done!" << endl;
}


/**
 * Function to write the file header
 * 
 * @param outFS  The file handle for writing data
 * @param width  The image width for some math
 * @param height The image height for some calculations
 * @pre outFS, width, height File needs to have been opened, needs width + height from stdin
 * @post Writes the file header info of the bmp image
**/
void fileHeader(ofstream& outFS, const uint32_t& width, const uint32_t& height){
    // Various needed integers for the first part of the heading
    uint32_t offset = 54;
    uint16_t reserved = 0;
    char signature[2] = { 'B', 'M' };

    // Some math needed for the file size (the rest is used in the other function)
    uint32_t rowStride = (width * 3 + 3) & ~3u;
    uint32_t imageSize = rowStride * static_cast<uint32_t>(abs(static_cast<int32_t>(height)));
    uint32_t fileSize = 14u + 40u + imageSize;

    
    // Starting the file header
    // File signature "BM"
    // The file size eg. how many bytes it will CONSUME
    // Reserved space, empty
    // Offset, how many bytes to skip when loading values
    
    outFS.write(signature, 2);
    outFS.write(reinterpret_cast<const char*>(&fileSize), 4);
    outFS.write(reinterpret_cast<const char*>(&reserved), 2);
    outFS.write(reinterpret_cast<const char*>(&reserved), 2);
    outFS.write(reinterpret_cast<const char*>(&offset), 4);
}

/**  
 * Function that writes the info header of the file
 * 
 * @param outFS The file handle for writing data
 * @param width File width, needed to tell the file handler how W I D E the file is
 * @param height File height, needed to tell the file handler how TALL the file is
 * @pre outfs, width, height File needs to have been opened, needs width + height from stdin
 * @post Writes the info header fo the bmp image
**/
void infoHeader(ostream& outFS, const uint32_t& width, const uint32_t& height){
    // Many variables needed to tell the Microsoft Wizzard what to do
    const uint32_t headerSize = 40;
    const uint16_t planes = 1;
    const uint16_t bitsPerPixel = 24;
    const uint32_t compression = 0;
    const uint32_t DPIX = 2835;
    const uint32_t DPIY = 2835;
    const uint32_t colorsUsed = 0;
    const uint32_t importantColors = 0;
    int32_t w32 = static_cast<int32_t>(width);
    int32_t h32 = static_cast<int32_t>(height);

    // Some math formulas for the header. Getting how many values per row,
    // the size of the image (total pixels), and then the file size
    uint32_t rowStride = (width * 3 + 3) & ~3u;
    uint32_t imageSize = rowStride * static_cast<uint32_t>(abs(static_cast<int32_t>(height)));

    // Now that everything is set we have to write it all out to the file... yay... 
    // The header size (defined in other function)
    // File width
    // File height
    // Planes the amount of planes (not real ones, just needs to be 1 or windows gets mad)
    // Bits per pixel whether it is RGB or RGBA
    // File compression (that's for babies!)
    // Image size (PX this time)
    // DPIX is the pixels/meter on the X axis
    // DPIY is the pixels/meter on the Y axis
    // Colors used (0 for full spectrum)
    // Important colors (idk man)

    outFS.write(reinterpret_cast<const char*>(&headerSize), 4);
    outFS.write(reinterpret_cast<const char*>(&w32), 4);
    outFS.write(reinterpret_cast<const char*>(&h32), 4);
    outFS.write(reinterpret_cast<const char*>(&planes), 2);
    outFS.write(reinterpret_cast<const char*>(&bitsPerPixel), 2);
    outFS.write(reinterpret_cast<const char*>(&compression), 4);
    outFS.write(reinterpret_cast<const char*>(&imageSize), 4);
    outFS.write(reinterpret_cast<const char*>(&DPIX), 4);
    outFS.write(reinterpret_cast<const char*>(&DPIY), 4);
    outFS.write(reinterpret_cast<const char*>(&colorsUsed), 4);
    outFS.write(reinterpret_cast<const char*>(&importantColors), 4);
}


/**
 * Function to get rgb arguments and colorscale
 * 
 * @param r   Red color starting point
 * @param g   Green color starting point
 * @param b   Blue color starting point
 * @param max Max variable difference, eg. 0-255 per gradient
 * @pre Empty or filled values will be overwritten
 * @post Updates r, b, b, and maximum values for gradient generation 
**/
void getColorVal(uint8_t& r, uint8_t& g, uint8_t& b, int& max){
    // Taking colors and values from input
    // Red
    cout << "Enter the starting value for red: ";
    cin >> r;

    // Green
    cout << "Enter the starting value for green: ";
    cin >> g;

    // Blue
    cout << "Enter the starting value for blue: ";
    cin >> b;

    // Max value
    cout << "Enter the maximum value for colors, eg. 255 for a 0-255 color range: ";
    cin >> max;
}


/** 
 * Instead of writing a ppm file this one does bmp file 
 *
 * @param fileName     Whatever the file name is, will be passed and opened in the function
 * @param width        Image width
 * @param height       Image height
 * 
 * @pre fileName, width, height  Are all read from stdin
 * @post writes a bmp file, saves it, and closes it
**/
void writeBMP(const string& fileName, const uint32_t& width, const uint32_t& height){
    // Output stream handler
    ofstream outFS;

    // Openin the file
    outFS.open(fileName, ios::binary | ios::trunc);

    // Opening the file and then a sanity check as to whether it will work or not
    if (!outFS.is_open()) {
        cerr << "Error opening file: " << fileName << endl;
        return;
    }
    cout << "Writing to: " << filesystem::absolute(fileName) << "\n";

    // Cleans up the function code, writes the file header of the bmp file
    fileHeader(outFS, width, height);
    // Second part, info header
    infoHeader(outFS, width, height);

    // Padding so Microsoft doesn't yell at me :(
    uint32_t rowBytes = width * 3;
    uint32_t padSize  = (4 - (rowBytes % 4)) % 4;
    uint8_t  pad[3]   = {0,0,0};

    // Different variables needed for later
    // Boolean for smooth gradients (useful for resolutions above 255)
    bool bouncerRed = false, bouncerBlue = false, bouncerGreen;
    

    // Making the r, g, b values exist to the code along with the max gradient value
    uint8_t defaultRed = 0, defaultGreen = 0, defaultBlue = 0;
    int max = 0;

    getColorVal(defaultRed, defaultGreen, defaultBlue, max);

    uint8_t r = defaultRed, g = defaultGreen, b = defaultBlue;
    


    // After all of that work we can finally get to the juicy part!
    for (uint32_t y = 0; y < height; ++y){
        // Vertical gradient within bounding box of 0-255
        if (!bouncerBlue){
                ++b;
                bouncerBlue = (b >= max);
            }
        else {
                --b;
                bouncerBlue = !(b <= 0);
        }

        for (uint32_t x = 0; x < width; ++x){
            // Some boolean expressions to keep colors in bounds and smooth
            if (!bouncerRed){
                ++r;
                bouncerRed = (r >= max);
            }
            else {
                --r;
                bouncerRed = !(r <= 0);
            }     
            
            r = static_cast<uint8_t>(r);
            // r = 0;
            
            // Horizontal gradient
            g = static_cast<uint8_t>((r + b) / 2);
            
            // Shape? Arrows??
            // g = static_cast<uint8_t>(x % (b + 1));


            b = static_cast<uint8_t>(b);
            // b = 0;

            // Written as BGR instead of RGB becasue Microsoft
            outFS.write(reinterpret_cast<const char*>(&b), 1);
            outFS.write(reinterpret_cast<const char*>(&g), 1);
            outFS.write(reinterpret_cast<const char*>(&r), 1);

        }
        r = defaultRed;
        // sy = randomy;
        bouncerRed = false;
        // cout << sx << " y: " << y << endl;
        // Padding so big Micro does not get angry
        outFS.write(reinterpret_cast<const char*>(pad), padSize);
    }
    outFS.close();
}
/**
 * Function that replaces main() to make some folks happy
 * @pre nothing
 * @post takes input, sends it to the appropriate file writer and then makes the appropriate image
 
**/

/**
 * Function to get the file type input, saves 2 lines in main()
 * 
 * @param inputItem  what string will get modified
 * @pre inputItem    Whatever the string was before will become anew
 * @post a new string for whatever file type you are calling
**/
void getfileTypeInput(string& inputItem){
    cout << "Enter the file type to make. ppm or bmp: ";
    getline(cin, inputItem);
}

/**
 * Function to get the file name
 * 
 * @param fileName  String to modify from input
 * @pre any empty string 
 * @post modifies a string used for file i/o
**/
void getFileName(string& fileName){
    // Getting the ppm name to write to
    cout << "Input the file name in bmp format: ";
    getline(cin, fileName);
}

/**
 * A function to get user width and height from input
 * 
 * @param width   An integer for the image width
 * @param height  Another integer dictating whatever the image height will be
 * @pre width, height Any integer that will be served for the width and height
 * @post Modifies the width and height of the images
**/
void getWidthHeight(int& width, int& height){
    // Getting length and width
    cout << "Enter the file's width: ";
    cin >> width;
    cout << "Enter the file's height: ";
    cin >> height;
}

int main(){

    // Different string needed for future purposes
    string fileType, fileName;

    // Variables to take from input
    int width = 0, height = 0;

    while (fileType != "q"){
        getfileTypeInput(fileType);
        
        if (fileType == "ppm"){
            // Getting the ppm name to write to
            getFileName(fileName);
            getWidthHeight(width, height);

            writePPM(fileName, width, height);
        }
        else if (fileType == "bmp"){
            // Getting bmp file name and then width + height
            getFileName(fileName);
            getWidthHeight(width, height);

            // Function to write and close file
            writeBMP(fileName, width, height);
        }
        // else {
        //     cout << "Error with inpu! Please try again!" << endl;
        // }
    }

    return 0;
}