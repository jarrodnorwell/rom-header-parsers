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
        {{0x104, 0x2F},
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
        {{0x134, 0x0F},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::string value(bytes, '\0');
             stream.read(value.data(), bytes);

             printf("Title: %s\n", value.c_str());
         }},
        {{0x13F, 0x04},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::string value(bytes, '\0');
             stream.read(value.data(), bytes);

             if (std::all_of(value.begin(), value.end(), [](char character)
                             { return character == '\0'; }))
                 printf("Manufacturer Code: None\n");
             else
                 printf("Manufacturer Code: %s\n", value.c_str());
         }},
        {{0x143, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             std::map<uint8_t, std::string> values{
                 {0x00, "DMG Mode Only (0x00)"},
                 {0x80, "CGB Enhanced (0x80)"},
                 {0xC0, "CGB Exclusive (0xC0)"}};

             for (auto &byte : value)
                 printf("CGB Flag: %s\n", values.at(byte).c_str());
         }},
        {{0x144, 0x02},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::string value(bytes, '\0');
             stream.read(value.data(), bytes);

             printf("New Licensee Code: 0x%s\n", value.c_str());
         }},
        {{0x146, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::string value(bytes, '\0');
             stream.read(value.data(), bytes);

             std::map<uint8_t, std::string> values{
                 {0x00, "No SGB Functions (0x00)"},
                 {0x03, "Supports SGB Functions (0x03)"}};

             for (auto &byte : value)
                 printf("SGB Flag: %s\n", values.at(byte).c_str());
         }},
        {{0x147, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             std::map<uint8_t, std::string> values{
                 {0x00, "ROM Only (0x00)"},
                 {0x01, "MBC1 (0x01)"},
                 {0x02, "MBC1 + RAM (0x02)"},
                 {0x03, "MBC1 + RAM + Battery (0x03)"},
                 {0x05, "MBC2 (0x05)"},
                 {0x06, "MBC2 + Battery (0x06)"},
                 {0x08, "ROM + RAM (0x08)"},
                 {0x09, "ROM + RAM + Battery (0x09)"},
                 {0x0B, "MMM01 (0x0B)"},
                 {0x0C, "MMM01 + RAM (0x0C)"},
                 {0x0D, "MMM01 + RAM + Battery (0x0D)"},
                 {0x0F, "MBC3 + Timer + Battery (0x0F)"},
                 {0x10, "MBC3 + Timer + RAM + Battery (0x10)"},
                 {0x11, "MBC3 (0x11)"},
                 {0x12, "MBC3 + RAM (0x12)"},
                 {0x13, "MBC3 + RAM + Battery (0x13)"},
                 {0x15, "MBC4 (0x15)"},
                 {0x16, "MBC4 + RAM (0x16)"},
                 {0x17, "MBC4 + RAM + Battery (0x17)"},
                 {0x19, "MBC5 (0x19)"},
                 {0x1A, "MBC5 + RAM (0x1A)"},
                 {0x1B, "MBC5 + RAM + Battery (0x1B)"},
                 {0x1C, "MBC5 + Rumble (0x1C)"},
                 {0x1D, "MBC5 + Rumble + RAM (0x1D)"},
                 {0x1E, "MBC5 + Rumble + RAM + Battery (0x1E)"},
                 {0xFC, "Pocket Camera (0xFC)"},
                 {0xFD, "Bandai TAMA5 (0xFD)"},
                 {0xFE, "HuC3 (0xFE)"},
                 {0xFF, "HuC1 + RAM + Battery (0xFF)"}};

             for (auto &byte : value)
                 printf("Cartridge Type: %s\n", values.at(byte).c_str());
         }},
        {{0x148, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             std::map<uint8_t, std::string> values{
                 {0x00, "32 KiB (No ROM Banking) (0x00)"},
                 {0x01, "64 KiB (4 Banks) (0x01)"},
                 {0x02, "128 KiB (8 Banks) (0x02)"},
                 {0x03, "256 KiB (16 Banks) (0x03)"},
                 {0x04, "512 KiB (32 Banks) (0x04)"},
                 {0x05, "1 MiB (64 Banks; 63 Used by MBC1) (0x05)"},
                 {0x06, "2 MiB (128 Banks; 125 Used by MBC1) (0x06)"},
                 {0x07, "4 MiB (256 Banks) (0x07)"},
                 {0x52, "1.1 MiB (72 Banks) (0x52)"},
                 {0x53, "1.2 MiB (80 Banks) (0x53)"},
                 {0x54, "1.5 MiB (96 Banks) (0x54)"}};

             for (auto &byte : value)
                 printf("ROM Size: %s\n", values.at(byte).c_str());
         }},
        {{0x149, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             std::map<uint8_t, std::string> values{
                 {0x00, "None (0x00)"},
                 {0x01, "2 KiB (0x01)"},
                 {0x02, "8 KiB (0x02)"},
                 {0x03, "32 KiB (4 Banks of 8 KiB) (0x03)"}};

             for (auto &byte : value)
                 printf("RAM Size: %s\n", values.at(byte).c_str());
         }},
        {{0x14A, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             std::map<uint8_t, std::string> values{
                 {0x00, "Japanese (0x00)"},
                 {0x01, "Non-Japanese (0x01)"}};

             for (auto &byte : value)
                 printf("Destination Code: %s\n", values.at(byte).c_str());
         }},
        {{0x14B, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             if (result == 0x33)
                 printf("Old Licensee Code: Use New Licensee Code\n");
             else
                 printf("Old Licensee Code: 0x%02X\n", result);
         }},
        {{0x14C, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Mask ROM Version Number: 0x%02X\n", result);
         }},
        {{0x14D, 0x01},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint8_t result{value[0]};

             printf("Header Checksum: 0x%02X\n", result);
         }},
        {{0x14E, 0x02},
         [](std::ifstream &stream, int offset, int bytes)
         {
             stream.seekg(offset, std::ios::beg);
             std::vector<uint8_t> value(bytes);
             stream.read(reinterpret_cast<char *>(value.data()), bytes);

             uint16_t result{
                 static_cast<uint16_t>(
                     to_u16(value[0], 8) |
                     to_u16(value[1], 0))};

             printf("Global Checksum: 0x%04X\n", result);
         }}};

    for (auto &[offset_size, function] : map)
        function(file, offset_size.first, offset_size.second);

    return 0;
}