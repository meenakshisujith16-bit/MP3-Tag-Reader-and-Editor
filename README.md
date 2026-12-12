# MP3 Tag Reader and Editor

A command-line **MP3 Tag Reader and Editor developed using C programming** that allows users to read, display, and modify metadata information stored in MP3 audio files.

This project focuses on understanding ID3 metadata, binary file handling, structures, pointers, command-line argument parsing, and modular programming in C.

## Features

- **View MP3 Tags:** Read and display metadata information from MP3 files.
- **Edit MP3 Tags:** Modify the available metadata fields of an MP3 file.
- **Tag Information:** Work with ID3 tag fields such as title, artist, album, year, genre, and comments, as supported by the implementation.
- **Command-Line Operations:** Perform reading and editing operations using command-line arguments.
- **File Handling:** Open, read, modify, and write MP3 file data.
- **Tag Validation:** Check the availability and validity of MP3 tag information before processing.

## Technologies Used

- C Programming
- GCC Compiler
- Visual Studio Code
- Standard C Libraries
- File Handling
- Binary File Processing

## Project Structure

```text
MP3-Tag-Reader-and-Editor/
│
├── main.c
├── mp3_tag_reader.h
├── view.c
├── edit.c
├── types.h
├── common.h
├── Makefile
└── README.md
```

*Note: Adjust the project structure above to match your actual source files.*

## Getting Started

### Prerequisites

- GCC compiler
- Visual Studio Code or any C development environment
- Basic understanding of MP3 ID3 metadata

### Clone the Repository

```bash
git clone https://github.com/meenakshisujith16-bit/MP3-Tag-Reader-and-Editor.git
```

Navigate to the project directory:

```bash
cd MP3-Tag-Reader-and-Editor
```

### Compile the Project

```bash
gcc *.c -o mp3tag
```

### Run the Application

**Display MP3 tag information:**

```bash
./mp3tag -v sample.mp3
```

**Edit MP3 tag information:**

```bash
./mp3tag -e -t "New Title" sample.mp3
```

*Note: The command-line syntax above is illustrative. Use the exact options and argument order supported by your implementation.*

## Screenshots

Screenshots demonstrating the application's reading and editing functionalities will be added here.

## Concepts Demonstrated

- Structures and enumerations
- Pointers and function arguments
- Modular programming
- Command-line
