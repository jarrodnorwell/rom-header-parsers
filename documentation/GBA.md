# Game Boy Advance
Documentation pertaining to the ROM header of Game Boy Advance game roms

| Offset | Size (in bytes) | Description |
| :--- | :--- | :--- |
| 0x00 | 0x04 | ROM Entry Point |
| 0x04 | 0x9C | Nintendo Logo |
| 0x9C | 0x01 | Debugging Enabled |
| 0x9E | 0x01 | Cartridge Key Number MSBs |
| 0xA0 | 0x0C | Game Title |
| 0xAC | 0x04 | Game Code |
| 0xB0 | 0x02 | Maker Code |
| 0xB2 | 0x01 | Fixed Value |
| 0xB3 | 0x01 | Main Unit Code |
| 0xB4 | 0x01 | Device Type |
| 0xBC | 0x01 | Software Version |
| 0xBD | 0x01 | Header Checksum |

| 0xC0 | 0x04 | RAM Entry Point |
| 0xC4 | 0x01 | Boot Mode |
| 0xC5 | 0x01 | Slave ID Number |
| 0xE0 | 0x04 | Joybus Entry Point |