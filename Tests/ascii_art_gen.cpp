#include <Meka/Meka.hpp>


// The characters imma use for the different brightness levels arranged from least bright to most bright
constexpr char BrightnessChars[] = "`.-':,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2EswqkPO6h9d4Vp0GbUAKXHm8RD#$Bg0MNWQ%&@";


// Ascii art generator class
class ASCII_ART_GEN : public mk::Layer {
private:
    path imgPath = "";

public:
	ASCII_ART_GEN(const path& imgPath) : imgPath(imgPath) {}

	virtual void OnAttach() override {

		// load pixel data
		struct ImgData { i32 width, height, nrChannels; } imgData;
		std::vector<u8> pixels = mk::LoadPixelData(imgPath, imgData.width, imgData.height, imgData.nrChannels, false);

		// format image data using a string stream
		std::stringstream ss;
		if (!pixels.empty()) {
			
			// Go through every pixel and add the appropriate characters to the string stream
			for (i32 p = 0; p < (imgData.width * imgData.height * imgData.nrChannels); p += imgData.nrChannels) {

                // move to the next line
				if ((p % (imgData.width * imgData.nrChannels)) == 0) {
					ss << "\n";
                    p += (imgData.width * imgData.nrChannels);
                }

                // Get the RGB color of the character. This doesn't account for grayscale images. TODO: fix this
                u8 RED =  	pixels[p + 0];
                u8 GREEN =	pixels[p + 1];
                u8 BLUE = 	pixels[p + 2];

                // Get the brightness character to represent the pixel.
                f64 brightnessLevel = static_cast<f64>(RED + GREEN + BLUE) / (255.0 * std::min(3, imgData.nrChannels));
                char brightnessChar = BrightnessChars[ static_cast<u32>(floor((1.0 - (1.0 / pow(64.0, brightnessLevel))) * 91.0)) ];

                // Draw the character.
                ss << "\033[38;2;" << static_cast<u32>(RED) << ";" << static_cast<u32>(GREEN) << ";" << static_cast<u32>(BLUE) << "m" << brightnessChar << "\033[0m";

            }
			
			// display the stuff
			MK_TRACE(
				"ASCII_ART_GEN",
				"Image was successfully read:\n\nimage path: \033[1;33m'{}'\033[0m\nresolution: \033[1;36m{}x{}\033[0m\nnrChannels: \033[1;36m{}\033[0m{}",
				imgPath.string(), imgData.width, imgData.height, imgData.nrChannels, ss.str()
			);

		}

        // exit the application
		mk::Application::Terminate();
	}
};


i32 main(i32 argc, char** argv) {

	// Check if the user entered the project path, and check if the project path is also a valid 'Meka' project.
	MK_ASSERT((argc >= 2), "Main", "Expected image path!!!");
	// MK_ASSERT((std::filesystem::exists(path(argv[1]) / ".meka")), "Main", "Expected the first arguement to be a valid project path. Try ./executable.exe <path to image>");

	// Init, Run, and Shutdown Application
	mk::Application::Init("Project");
	mk::Application::pushLayer(mk::MakeRef<ASCII_ART_GEN>(path(argv[1]).lexically_normal()));
	mk::Application::Run();
	mk::Application::Shutdown();

	return 0;
}