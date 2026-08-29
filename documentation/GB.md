# Game Boy
Documentation pertaining to the ROM header of Game Boy game roms

| Offset | Size (in bytes) | Description |
| :--- | :--- | :--- |
| 0x100 | 0x04 | ROM Entry Point |
| 0x104 | 0x2F | Nintendo Logo |
| 0x134 | 0x0F | Title |
| 0x13F | 0x04 | Manufacturer Code |
| 0x143 | 0x01 | CGB Flag |
| 0x144 | 0x02 | New Licensee Code |
| 0x146 | 0x01 | SGB Flag |
| 0x147 | 0x01 | Cartridge Type |
| 0x148 | 0x01 | ROM Size |
| 0x149 | 0x01 | RAM Size |
| 0x14A | 0x01 | Destination Code |
| 0x14B | 0x01 | Old Licensee Code |
| 0x14C | 0x01 | Mask ROM Version Number |
| 0x14D | 0x01 | Header Checksum |
| 0x14E | 0x02 | Global Checksum |