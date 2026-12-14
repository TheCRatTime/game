# game
**game** - roguelike-game about "gopnik"s.

## Description
This is alpha version of game, something can change and
something can break.

### Status
- **10k instead of kkkkkkkkkk**: **2k3j,3k2j** will be **kkjjj,kkkjj**
- Help command
- Wield-mechanic
- Fixed: gopnik health == 5\*gen_level and power == 1\*gen_level
- Help command
- New items: apple (food) and iron stick (weapon)

### To do
- Map Generation
- Dialogs and NPC
- More weapon and items.

## Features
- **C89**/**C90** code standard.
- **Readable code**: you can see a project and write roguelike by yourself!
- **GC**: no memory leaks. Never.

### Build
Needed:
- C Compiler
- CMake 3.10 and greater
- CMake builder (like GNU Make)

If you want change width and height:
```bash
# Change to your compiler
gcc init.c -o init
./init # Choose your width and height
```

Build:
```bash
cmake -B build
cd build/
cmake --build .
```

### Authors
TheCRatTime

### License
The project is under Apache 2.0 license
