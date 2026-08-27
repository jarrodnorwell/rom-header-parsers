# SEGA Genesis / Mega Drive
Documentation pertaining to the ROM header of SEGA Genesis and Mega Drive game roms

| Offset | Size (in bytes) | Description |
| :--- | :--- | :--- |
| 0x100 | 0x10 | System Type |
| 0x110 | 0x10 | Copyright & Release Date |
| 0x120 | 0x30 | Game Title (Domestic) |
| 0x150 | 0x30 | Game Title (Overseas) |
| 0x180 | 0x0E | Serial Number |
| 0x18E | 0x02 | ROM Checksum |
| 0x190 | 0x10 | Device Support |
| 0x1A0 | 0x08 | ROM Address Range |
| 0x1A8 | 0x08 | RAM Address Range |
| 0x1B0 | 0x0C | Extra Memory (incomplete) |
| 0x1BC | 0x0C | Modem Support |
| 0x1F0 | 0x03 | Region Support (half complete) |