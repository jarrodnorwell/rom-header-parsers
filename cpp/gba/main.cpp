#include <algorithm>
#include <cctype>
#include <filesystem>
#include <format>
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
        {{0x04, 0x9C},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             std::string result;
             for (auto &byte : value)
                 result.append(std::format("{:X} ", byte));

             auto trailing_whitespace{result.find_last_of(" ")};
             if (trailing_whitespace != std::string::npos)
                 result.erase(trailing_whitespace, 1);

             printf("Nintendo Logo: %s\n", result.c_str());
         }},
        {{0x9C, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Debugging Enabled: 0x%02X (0x%02X, 0x%02X)\n", result, result & 2, result & 7);
         }},
        {{0x9E, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Cartridge Key Number MSBs: 0x%02X (0x%02X, 0x%02X)\n", result, result & 0, result & 1);
         }},
        {{0xA0, 0x0C},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::string value(bytes, '\0');
             stream.read(value.data(), bytes);

             printf("Game Title: %s\n", value.c_str());
         }},
        {{0xAC, 0x04},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::string value(bytes, '\0');
             stream.read(value.data(), bytes);

             printf("Game Code: %s\n", value.c_str());
         }},
        {{0xB0, 0x02},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::string value(bytes, '\0');
             stream.read(value.data(), bytes);

             printf("Maker Code: %s\n", value.c_str());
         }},
        {{0xB2, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Fixed Value: 0x%02X (%s)\n", result, result == 0x96 ? "Valid" : "Invalid");
         }},
        {{0xB3, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Main Unit Code: 0x%02X\n", result);
         }},
        {{0xB4, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             std::map<uint8_t, std::string> values{
                 {0x00, "0x9FFC000, 8 Mb"},
                 {0x01, "0x9FE2000, 1 Mb"}};

             printf("Device Type: 0x%02X (%s)\n", result, values.at(result & 7).c_str());
         }},
        {{0xBC, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Software Version Number: 0x%02X\n", result);
         }},
        {{0xBD, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Header Checksum: 0x%02X\n", result);
         }},
        {{0xC0, 0x04},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("RAM Entry Point: 0x%02X\n", result);
         }},
        {{0xC4, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             std::map<uint8_t, std::string> values{
                 {0x00, "Unknown (0x00)"},
                 {0x01, "Joybus Mode (0x01)"},
                 {0x02, "Normal Mode (0x02)"},
                 {0x03, "Multiplay Mode (0x03)"}};

             printf("Boot Mode: %s\n", values.at(result).c_str());
         }},
        {{0xC5, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             std::map<uint8_t, std::string> values{
                 {0x00, "Unknown (0x00)"},
                 {0x01, "Slave #1 (0x01)"},
                 {0x02, "Slave #2 (0x02)"},
                 {0x03, "Slave #3 (0x03)"}};

             if (result >= 0x04)
                 printf("Slave ID Number: Invalid\n");
             else
                 printf("Slave ID Number: %s\n", values.at(result).c_str());
         }},
        {{0xE0, 0x04},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Joybus Entry Point: 0x%02X\n", result);
         }}};

    for (auto &[offset_size, function] : map)
        function(file, offset_size.first, offset_size.second);

    return 0;
}