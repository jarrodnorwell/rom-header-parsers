# rom-header-parsers
Bunch of ROM header parsing tools written in multiple languages for multiple game systems

# Documentation
- [Game Boy](documentation/GB.md)
- [Game Boy Advance](documentation/GBA.md)
- [SEGA Genesis / Mega Drive](documentation/GENESIS_MD.md)

# C++
- [x] Game Boy
    - [Source Code](cpp/gb/main.cpp)
- [x] Game Boy Advance
    - [Source Code](cpp/gba/main.cpp)
- [x] SEGA Genesis / Mega Drive
    - [Source Code](cpp/genesis_md/main.cpp)

# Swift
- [x] Game Boy
    - **Building:** swift build -c release
    - **Running:** swift run GB path-to-rom.gb
    - [Source Code](swift/gb)