# meshtostl

A lightweight, command-line utility designed to convert any supported 3D mesh file format into the **STL (Stereolithography)** file format. Built using the [assimp](https://github.com/assimp/assimp) library, it efficiently handles geometry processing, triangulation, and normal vector generation during the conversion.

## Features

- **Broad Format Support**: Leverages the robust `assimp` library to import a wide variety of 3D formats (e.g., `.obj`, `.fbx`, `.gltf`, `.stl`, `.ply`, etc.).
- **Automatic Triangulation & Normal Calculation**: Ensures all geometry is converted to a triangle mesh with consistent face normals.
- **Command-Line Interface**: Easy to use via standard flags (`-i` for input, `-o` for output).
- **Safety Checks**: Prevents overwriting existing files unless the `-f` (force) flag is provided.

## Installation

### Prerequisites

1. **CMake** (version 3.18 or higher).
2. **Assimp** development libraries (installed via your package manager or built from source).

### Build Steps

```bash
make debug
make release
```

## Usage

```bash
./meshtostl -i <input_file> [-o <output_file>] [-f]
```

### Options

| Short | Long          | Description                                  |
|-------|---------------|----------------------------------------------|
| `-i`  | `--input`     | Path to the source 3D mesh file (required).  |
| `-o`  | `--output`    | Path for the resulting `.stl` file (optional; defaults to input name with `.stl` extension). |
| `-f`  | `--force`     | Overwrite the output file if it already exists. |
| `-h`  | `--help`      | Display usage information and exit.          |

### Examples

```bash
# Convert OBJ to STL, outputting to the same directory
./meshtostl -i model.obj -o model.stl

# Force overwrite existing file
./meshtostl -i model.obj -o model.stl -f

# Use default output filename (adds .stl extension)
./meshtostl -i model.obj

# Convert from a different directory
./meshtostl -i ../assets/model.obj -o output/model.stl
```
