import ArgumentParser
import Foundation

extension Int {
    static let base16: Int = 16
}

enum CartridgeType: UInt8 {
    case romOnly = 0x00

    case mbc1 = 0x01
    case mbc1RAM = 0x02
    case mbc1RAMBattery = 0x03

    case mbc2 = 0x05
    case mbc2Battery = 0x06

    case romRAM = 0x08
    case romRAMBattery = 0x09

    case mmm01 = 0x0B
    case mmm01RAM = 0x0C
    case mmm01RAMBattery = 0x0D

    case mbc3TimerBattery = 0x0F
    case mbc3TimerRAMBattery = 0x10
    case mbc3 = 0x11
    case mbc3RAM = 0x12
    case mbc3RAMBattery = 0x13

    case mbc4 = 0x15
    case mbc4RAM = 0x16
    case mbc4RAMBattery = 0x17

    case mbc5 = 0x19
    case mbc5RAM = 0x1A
    case mbc5RAMBattery = 0x1B
    case mbc5Rumble = 0x1C
    case mbc5RumbleRAM = 0x1D
    case mbc5RumbleRAMBattery = 0x1E

    case pocketCamera = 0xFC
    case bandaiTama5 = 0xFD
    case huc3 = 0xFE
    case huc1RAMBattery = 0xFF

    var string: String {
        switch self {
        case .romOnly:
            "ROM Only"
        case .mbc1:
            "MBC1"
        case .mbc1RAM:
            "MBC1 + RAM"
        case .mbc1RAMBattery:
            "MBC1 + RAM + Battery"
        case .mbc2:
            "MBC2"
        case .mbc2Battery:
            "MBC2 + Battery"
        case .romRAM:
            "ROM + RAM"
        case .romRAMBattery:
            "ROM + RAM + Battery"
        case .mmm01:
            "MMM01"
        case .mmm01RAM:
            "MMM01 + RAM"
        case .mmm01RAMBattery:
            "MMM01 + RAM + Battery"
        case .mbc3TimerBattery:
            "MBC3 + Timer + Battery"
        case .mbc3TimerRAMBattery:
            "MBC3 + Timer + RAM + Battery"
        case .mbc3:
            "MBC3"
        case .mbc3RAM:
            "MBC3 + RAM"
        case .mbc3RAMBattery:
            "MBC3 + RAM + Battery"
        case .mbc4:
            "MBC4"
        case .mbc4RAM:
            "MBC4 + RAM"
        case .mbc4RAMBattery:
            "MBC4 + RAM + Battery"
        case .mbc5:
            "MBC5"
        case .mbc5RAM:
            "MBC5 + RAM"
        case .mbc5RAMBattery:
            "MBC5 + RAM + Battery"
        case .mbc5Rumble:
            "MBC5 + Rumble"
        case .mbc5RumbleRAM:
            "MBC5 + Rumble + RAM"
        case .mbc5RumbleRAMBattery:
            "MBC5 + Rumble + RAM + Battery"
        case .pocketCamera:
            "Pocket Camera"
        case .bandaiTama5:
            "Bandai TAMA5"
        case .huc3:
            "HuC3"
        case .huc1RAMBattery:
            "HuC1 + RAM + Battery"
        }
    }
}

enum CGBType: UInt8 {
    case dmgModeOnly = 0x00

    case cgbEnhanced = 0x80
    case cgbExclusive = 0xC0

    var string: String {
        switch self {
        case .dmgModeOnly:
            "DMG Mode Only"
        case .cgbEnhanced:
            "CGB Enhanced"
        case .cgbExclusive:
            "CGB Exclusive"
        }
    }
}

enum DestinationCode: UInt8 {
    case japanese = 0x00
    case nonJapanese = 0x01

    var string: String {
        switch self {
        case .japanese:
            "Japanese"
        case .nonJapanese:
            "Non-Japanese"
        }
    }
}

enum RAMSize: UInt8 {
    case none = 0x00

    case size2KiB = 0x01
    case size8KiB = 0x02
    case size32KiB = 0x03

    var string: String {
        switch self {
        case .none:
            "None"
        case .size2KiB:
            "2 KiB"
        case .size8KiB:
            "8 KiB"
        case .size32KiB:
            "32 KiB (4 Banks of 8 KiB)"
        }
    }
}

enum ROMSize: UInt8 {
    case size32KiB = 0x00
    case size64KiB = 0x01
    case size128KiB = 0x02
    case size256KiB = 0x03
    case size512KiB = 0x04

    case size1MiB = 0x05
    case size2MiB = 0x06
    case size4MiB = 0x07

    case size1_1MiB = 0x52
    case size1_2MiB = 0x53
    case size1_5MiB = 0x54

    var string: String {
        switch self {
        case .size32KiB:
            "32 KiB (No ROM Banking)"
        case .size64KiB:
            "64 KiB (4 Banks)"
        case .size128KiB:
            "128 KiB (8 Banks)"
        case .size256KiB:
            "256 KiB (16 Banks)"
        case .size512KiB:
            "512 KiB (32 Banks)"
        case .size1MiB:
            "1 MiB (64 Banks; 63 Used by MBC1)"
        case .size2MiB:
            "2 MiB (128 Banks; 125 Used by MBC1)"
        case .size4MiB:
            "4 MiB (256 Banks)"
        case .size1_1MiB:
            "1.1 MiB (72 Banks)"
        case .size1_2MiB:
            "1.2 MiB (80 Banks)"
        case .size1_5MiB:
            "1.5 MiB (96 Banks)"
        }
    }
}

enum SGBType: UInt8 {
    case noSGBFunctions = 0x00
    case supportsSGBFunctions = 0x03

    var string: String {
        switch self {
        case .noSGBFunctions:
            "No SGB Functions"
        case .supportsSGBFunctions:
            "Supports SGB Functions"
        }
    }
}

@main struct GB: ParsableCommand {
    @Argument var path: String

    mutating func run() throws {
        if let handle: FileHandle = FileHandle(forReadingAtPath: path) {
            if let data: Data = try handle.read(upToCount: 0x150) {
                let bytes: [UInt8] = [UInt8](data)

                print(
                    "Nintendo Logo:",
                    bytes[0x104...0x133].map { byte in
                        String(byte, radix: .base16, uppercase: true)
                    }.joined(separator: " ")
                )

                print(
                    "Game Title:",
                    bytes[0x134...0x143].map { byte in
                        String(UnicodeScalar(byte))
                    }.joined(separator: "")
                )

                let manufacturerCode: String = bytes[0x13F...0x142].map { byte in
                    String(UnicodeScalar(byte))
                }.joined(separator: "")

                if manufacturerCode.replacingOccurrences(of: "\0", with: "").isEmpty {
                    print(
                        "Manufacturer Code: None")
                } else {
                    print(
                        "Manufacturer Code:", manufacturerCode)
                }

                if let cgbType: CGBType = CGBType(rawValue: bytes[0x143]) {
                    print(
                        "CGB Type:", cgbType.string,
                        "(\(String(format: "0x%02X", cgbType.rawValue)))")
                } else {
                    print("CGB Type: Unknown")
                }

                print(
                    "New Licensee Code:",
                    String(
                        format: "0x%@",
                        bytes[0x144...0x145].map { byte in
                            String(UnicodeScalar(byte))
                        }.joined(separator: ""))
                )

                if let sgbType: SGBType = SGBType(rawValue: bytes[0x146]) {
                    print(
                        "SGB Type:", sgbType.string,
                        "(\(String(format: "0x%02X", sgbType.rawValue)))")
                } else {
                    print("SGB Type: Unknown")
                }

                if let cartridgeType: CartridgeType = CartridgeType(rawValue: bytes[0x147]) {
                    print(
                        "Cartridge Type:", cartridgeType.string,
                        "(\(String(format: "0x%02X", cartridgeType.rawValue)))")
                } else {
                    print("Cartridge Type: Unknown")
                }

                if let romSize: ROMSize = ROMSize(rawValue: bytes[0x148]) {
                    print(
                        "ROM Size:", romSize.string,
                        "(\(String(format: "0x%02X", romSize.rawValue)))")
                } else {
                    print("ROM Size: Unknown")
                }

                if let ramSize: RAMSize = RAMSize(rawValue: bytes[0x149]) {
                    print(
                        "RAM Size:", ramSize.string,
                        "(\(String(format: "0x%02X", ramSize.rawValue)))")
                } else {
                    print("RAM Size: Unknown")
                }

                if let destinationCode: DestinationCode = DestinationCode(rawValue: bytes[0x14A]) {
                    print(
                        "Destination Code:", destinationCode.string,
                        "(\(String(format: "0x%02X", destinationCode.rawValue)))")
                } else {
                    print("Destination Code: Unknown")
                }

                if bytes[0x14B] == 0x33 {
                    print("Old Licensee Code: Use New Licensee Code")
                } else {
                    print(
                        "Old Licensee Code:", String(format: "0x%02X", bytes[0x14B]))
                }

                print(
                    "Mask ROM Version Number:",
                    String(format: "0x%02X", bytes[0x14C]))

                print("Header Checksum:", String(format: "0x%02X", bytes[0x14D]))

                print(
                    "Global Checksum:",
                    String(
                        format: "0x%@",
                        bytes[0x14E..<0x150].map { byte in
                            String(byte, radix: .base16, uppercase: true)
                        }.joined(separator: ""))
                )
            }
        }
    }
}
