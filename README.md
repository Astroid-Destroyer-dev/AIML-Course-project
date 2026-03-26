# Automated File Organizer

A lightweight **C-based file organizer** that automatically sorts files in a given directory into categorized folders based on file type. Files that do not match any predefined type are moved to an **Unknown** folder.  

This program also logs all actions with timestamps and handles duplicate file names.

---

## Features

- Automatically organizes files by type:
  - **Documents:** `.txt`, `.pdf`, `.doc`, `.docx`, `.odt`, `.rtf`
  - **Spreadsheets:** `.xls`, `.xlsx`, `.csv`
  - **Presentations:** `.ppt`, `.pptx`
  - **Images:** `.jpg`, `.jpeg`, `.png`, `.gif`, `.bmp`, `.tiff`, `.svg`
  - **Audio:** `.mp3`, `.wav`, `.aac`, `.flac`, `.ogg`
  - **Videos:** `.mp4`, `.mkv`, `.mov`, `.avi`, `.flv`, `.wmv`
  - **Archives:** `.zip`, `.rar`, `.7z`, `.tar`, `.gz`
  - **Code:** `.c`, `.cpp`, `.py`, `.java`, `.js`, `.html`, `.css`, `.php`, `.rb`, `.cs`
- Moves unknown file types to `Unknown` folder.
- Handles duplicate files by appending counters (`_1`, `_2`, etc.).
- Logs every action and error to `file_organizer.log`.
- Works on both **Windows** and **WSL/Linux**.

---

## Requirements

- **C Compiler**: GCC or any standard C compiler.
- **Operating System**: Windows or Linux (WSL included).
- Terminal/Command Prompt access.
- Read/write permissions for the target directory.

---

## Installation

### Windows
1. Install [GCC via MinGW](https://www.mingw-w64.org/) or use Visual Studio C compiler.  
2. Clone the repository:
   ```bash
   git clone https://github.com/Astroid-Destroyer-dev/AIML-Course-project
   cd AIML-Course-project

3. Compile the program:
    ```bash 
    gcc file_organizer.c -o file_organizer.exe
    ```
WSL / Linux

Make sure GCC is installed:
```
sudo apt update
sudo apt install build-essential
```
Clone the repository:
```
git clone https://github.com/Astroid-Destroyer-dev/AIML-Course-project
   cd AIML-Course-project
   
```
Compile the program:

gcc file_organizer.c -o file_organizer    