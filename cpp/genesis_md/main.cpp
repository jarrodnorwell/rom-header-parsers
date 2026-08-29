#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <ranges>
#include <regex>
#include <string>

auto to_u16 = [](uint8_t value, int sa) -> uint16_t
{
	return static_cast<uint16_t>(value << sa);
};

auto to_u32 = [](uint8_t value, int sa) -> uint32_t
{
	return static_cast<uint32_t>(value << sa);
};

int main(int argc, char *argv[])
{
	if (argc == 1)
		return -1;

	auto path{std::filesystem::path{argv[1]}};
	if (!std::filesystem::exists(path))
		return -1;

	if (!std::filesystem::is_regular_file(path))
		return -1;

	std::ifstream file{path, std::ios::ate | std::ios::binary};

	std::map<std::pair<int, int>, std::function<void(std::ifstream &, int, int)>> map{
		{{0x100, 0x10},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::string value(bytes, '\0');
			 stream.read(value.data(), bytes);

			 printf("System Type: %s\n", value.c_str());
		 }},
		{{0x110, 0x10},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::string value(bytes, '\0');
			 stream.read(value.data(), bytes);

			 std::regex pattern{R"(\(([^)]+)\)(\S+)\s+(\S+)\.(\S+))"};
			 std::smatch match;

			 if (std::regex_match(value, match, pattern))
			 {
				 printf("Publisher: %s\n", match[2].str().c_str());
				 printf("Release Year: %s\n", match[3].str().c_str());
				 printf("Release Month: %s\n", match[4].str().c_str());
			 }
		 }},
		{{0x120, 0x30},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::string value(bytes, '\0');
			 stream.read(value.data(), bytes);

			 printf("Game Title (Domestic): %s\n", value.c_str());
		 }},
		{{0x150, 0x30},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::string value(bytes, '\0');
			 stream.read(value.data(), bytes);

			 printf("Game Title (Overseas): %s\n", value.c_str());
		 }},
		{{0x180, 0x0E},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::string value(bytes, '\0');
			 stream.read(value.data(), bytes);

			 std::regex pattern{R"((\S{2})\s+(\S{8})-(\S{2}))"};
			 std::smatch match;

			 if (std::regex_match(value, match, pattern))
			 {
				 std::map<std::string, std::string> values{
					 {"GM", "Game"},
					 {"AI", "Aid"},
					 {"OS", "Boot ROM (TMSS)"},
					 {"BR", "Boot ROM (SEGA CD)"}};

				 auto serial_number{match[1].str()};
				 serial_number.erase(std::remove_if(serial_number.begin(), serial_number.end(), [](char character)
													{ return std::isspace(character); }),
									 serial_number.end());

				 printf("Software Type: %s\n", values.at(serial_number).c_str());
				 printf("Serial Number: %s\n", match[2].str().c_str());
				 printf("Revision: %s\n", match[3].str().c_str());
			 }
		 }},
		{{0x18E, 0x2},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::vector<uint8_t> value(bytes);
			 stream.read(reinterpret_cast<char *>(value.data()), bytes);

			 uint16_t result{
				 static_cast<uint16_t>(
					 to_u16(value[0], 8) |
					 to_u16(value[1], 0))};

			 printf("ROM Checksum: 0x%04X\n", result);
		 }},
		{{0x190, 0x10},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::string value(bytes, '\0');
			 stream.read(value.data(), bytes);

			 std::map<std::string, std::string> devices{
				 {"J", "3-Button Controller"},
				 {"6", "6-Button Controller"},
				 {"0", "Master System Controller"},
				 {"A", "Analog Joystick"},
				 {"4", "Multitap Adapter"},
				 {"G", "Light Gun"},
				 {"L", "SEGA Activator"},
				 {"M", "Mouse"},
				 {"B", "Trackball"},
				 {"T", "Graphics Tablet"},
				 {"V", "Paddle Controller"},
				 {"K", "Keyboard/Keypad"},
				 {"R", "RS-232 Serial Device"},
				 {"P", "Printer"},
				 {"C", "SEGA CD"},
				 {"F", "Floppy Disk Drive"},
				 {"D", "Download Device"}};

			 value.erase(std::remove_if(value.begin(), value.end(), [](char character)
										{ return std::isspace(character); }),
						 value.end());

			 for (auto &character : value)
				 printf("Device Support: %s\n", devices.at(std::string{character}).c_str());
		 }},
		{{0x1A0, 0x8},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::vector<uint8_t> value(bytes);
			 stream.read(reinterpret_cast<char *>(value.data()), bytes);

			 uint32_t start_result{
				 to_u32(value[0], 24) |
				 to_u32(value[1], 16) |
				 to_u32(value[2], 8) |
				 to_u32(value[3], 0)};

			 uint32_t end_result{
				 to_u32(value[4], 24) |
				 to_u32(value[5], 16) |
				 to_u32(value[6], 8) |
				 to_u32(value[7], 0)};

			 printf("ROM address range: 0x%08X - 0x%08X\n", start_result, end_result);
		 }},
		{{0x1A8, 0x8},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::vector<uint8_t> value(bytes);
			 stream.read(reinterpret_cast<char *>(value.data()), bytes);

			 uint32_t start_result{
				 to_u32(value[0], 24) |
				 to_u32(value[1], 16) |
				 to_u32(value[2], 8) |
				 to_u32(value[3], 0)};

			 uint32_t end_result{
				 to_u32(value[4], 24) |
				 to_u32(value[5], 16) |
				 to_u32(value[6], 8) |
				 to_u32(value[7], 0)};

			 printf("RAM address range: 0x%08X - 0x%08X\n", start_result, end_result);
		 }},
		{{0x1B0, 0x0C},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 printf("TODO: Extra Memory\n");
		 }},
		{{0x1BC, 0x0C},
		 [](std::ifstream &stream, int offset, int bytes)
		 {
			 stream.seekg(offset, std::ios::beg);
			 std::string value(bytes, '\0');
			 stream.read(value.data(), bytes);

			 std::regex pattern{R"(^MO([A-Z]{4})(\d{2})\.(\d)(\d{2})$)"};
			 std::smatch match;

			 if (std::regex_match(value, match, pattern))
			 {
				 printf("Publisher: %s\n", match[1].str().c_str());
				 printf("Game Number: %s\n", match[2].str().c_str());
				 printf("Version: %s\n", match[3].str().c_str());

				 std::map<std::string, std::pair<std::string, std::string>> values{
					 {"00", {"Yes (No Mic)", "No"}},
					 {"10", {"Yes (Mic)", "No"}},
					 {"20", {"No", "Yes (No Mic)"}},
					 {"30", {"No", "Yes (Mic)"}},
					 {"40", {"Yes (No Mic)", "Yes (No Mic)"}},
					 {"50", {"Yes (Mic)", "Yes (Mic)"}},
					 {"60", {"Yes (No Mic)", "Yes (Mic)"}},
					 {"70", {"Yes (Mic)", "Yes (No Mic)"}}};

				 printf("Modem Support (Domestic): %s\n", values.at(match[4].str()).first.c_str());
				 printf("Modem Support (Overseas): %s\n", values.at(match[4].str()).second.c_str());
			 }
		 }}};

	for (auto &[offset_size, function] : map)
		function(file, offset_size.first, offset_size.second);

	return 0;
}