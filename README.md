# MP3 Tag Viewer and Editor in C

A command-line tool written in C that reads and edits the **ID3v2 metadata tags** of an MP3 file: title, artist, album, year, content (genre), and comment. It works directly on the raw bytes of the file, with no external libraries.

## Features

- View the metadata tags stored in an MP3 file
- Edit the title, artist, album, year, content, or comment
- Built-in help screen (`--help`)
- Edits are written to a temporary copy of the file, which then replaces the original, so the audio data is preserved

## How It Works

An MP3 file with ID3v2 tags starts with a 10-byte ID3 header, followed by a series of **frames**. Each frame looks like this:

| Part | Size | Description |
|------|------|-------------|
| Frame ID | 4 bytes | For example `TIT2` for the title |
| Frame size | 4 bytes | Big-endian, so the program swaps the byte order |
| Flags | 2 bytes | Frame flags |
| Text encoding | 1 byte | Encoding of the text that follows |
| Content | size - 1 bytes | The text itself |

The tool maps command-line options to frame IDs:

| Option | Frame ID | Field |
|--------|----------|-------|
| `-t` | `TIT2` | Title |
| `-a` | `TPE1` | Artist |
| `-A` | `TALB` | Album |
| `-y` | `TYER` | Year |
| `-c` | `TCON` | Content |
| `-C` | `COMM` | Comment |

To **view**, it reads the first six frames and prints each one. To **edit**, it copies the file frame by frame, replaces the content of the chosen frame, writes the new frame size, then copies the rest of the file unchanged.

## Project Structure

```
.
├── mp3_main.c     # Entry point
├── functions.c    # Command-line validation, endianness helper
├── mp3_view.c     # View logic and tag name conversion
├── mp3_edit.c     # Edit logic
├── mp3_header.h   # Struct and function declarations
├── Makefile
└── sample.mp3     # Sample MP3 file with ID3v2 tags
```

## Requirements

- GCC (or any C compiler)
- Linux, macOS, or WSL
- An MP3 file with ID3v2.3 tags

## Build

```bash
git clone https://github.com/<your-username>/<repo-name>.git
cd <repo-name>
make
```

Or compile manually:

```bash
gcc -Wall -o mp3tag mp3_main.c functions.c mp3_view.c mp3_edit.c
```

## Usage

### Help

```bash
./mp3tag --help
```

### View tags

```bash
./mp3tag -v <file.mp3>
```

Example output (values depend on your file):

```
Title     Song Name
Artist    Artist Name
Album     Album Name
Year      2020
Content   Genre
Composer  Comment text
```

### Edit a tag

```bash
./mp3tag -e <option> "<new text>" <file.mp3>
```

Examples:

```bash
./mp3tag -e -t "New Title" sample.mp3     # change title
./mp3tag -e -a "New Artist" sample.mp3    # change artist
./mp3tag -e -A "New Album" sample.mp3     # change album
./mp3tag -e -y 2024 sample.mp3            # change year
./mp3tag -e -c "Pop" sample.mp3           # change content/genre
./mp3tag -e -C "My comment" sample.mp3    # change comment
```

Always keep a backup of your MP3 file before editing.

## Known Limitations and Planned Improvements

- [ ] `edit()` opens `sample.mp3` instead of the file name given on the command line, so editing only works correctly on a file named `sample.mp3`
- [ ] The ID3 header size (first 10 bytes) is not updated when a frame grows or shrinks, so some players may misread long edits
- [ ] The `--help` text lists `-m` for content and `-c` for comment, but the code uses `-c` for content and `-C` for comment
- [ ] The `COMM` frame is labelled "Composer" when viewing
- [ ] Only the first six frames are read, and they are assumed to be in the order title, artist, album, year, content, comment
- [ ] Only ID3v2.3 is handled (frame sizes in ID3v2.4 are synchsafe)
- [ ] Argument validation is incomplete: missing arguments can crash the program, and an invalid edit option is not rejected
- [ ] No error handling when the MP3 file cannot be opened

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m "Add my feature"`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

## License

Distributed under the MIT License. See `LICENSE` for details.
