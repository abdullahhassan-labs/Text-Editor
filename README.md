 Text Editor
A modern rich-text editor built with Qt 6 and C++. It provides file management, rich text formatting,
file explorer integration, search and replace functionality, document navigation, and support for a custom
document format.
**Features**
File Management
Create new documents
Open existing documents
Save documents
Automatic save to currently opened file
Custom .ted document format
Rich Text Editing
Bold
Italic
Underline
Font family selection
Font size selection
Text alignment
Left Align
Center Align
Right Align
Justify
File Explorer
Open any folder
Browse files through a sidebar explorer
Double-click files to open
Supports .ted and plain text files
Search & Replace
Find text inside documents
Replace occurrences while preserving formatting
Document Navigation
Back navigation
Forward navigation
File history tracking using stacks
User Interface
Modern toolbar-based design
Custom QSS styling
Sidebar file explorer
Status bar with:
Word count
Character count
Cursor information
Keyboard Shortcuts
Shortcut	Action
Ctrl + F	Find
Ctrl + H	Replace
Alt + Left	Previous Document
Alt + Right	Next Document
Custom Document Format
Text Editor uses a custom .ted extension.

Unlike plain text documents, .ted files preserve:

Text formatting
Font styles
Font sizes
Text alignment
Rich text content
This allows documents to be reopened without losing formatting.

Technologies Used
C++
Qt 6
Qt Widgets
QSS Styling
## Build Instructions

### Requirements

- Qt 6.x
- CMake 3.16+
- MinGW or MSVC Compiler

### Build

```bash
cmake -B build
cmake --build build

Run
./build/TextEditor.exe
Future Improvements
Dark mode
Multiple document tabs
Recent documents menu
Undo/Redo history
Export to PDF
Spell checking
Syntax highlighting
Auto-save and recovery
Author

Abdullah Hassan

Built using Qt 6 and C++.
