# Phonebook Management System (DAA Mini Project)

Menu-driven C++ contact manager demonstrating **Linear Search**, **Merge Sort**, and **Binary Search** with file persistence (`contacts.txt`), paired with a standalone dark-UI browser prototype (`localStorage`).

## Features
- **CRUD operations:** Add, display, search, update, and delete contacts (name, phone, email).
- - **Algorithms:** Linear Search (`O(n)` worst-case), Merge Sort (`O(n log n)`), and Binary Search (`O(log n)` on sorted data).
- **Persistence:** Loads and saves records via `contacts.txt` in the C++ workflow.
- **Optional Web UI:** Separate browser prototype with search, sorting, favorites, and `localStorage`.

## Run the C++ App (Windows / PowerShell)
```bash
g++ main.cpp -o phonebook.exe
.\phonebook.exe
