# Tour Package Management System

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![STL](https://img.shields.io/badge/STL-Standard_Template_Library-orange.svg)
![Console](https://img.shields.io/badge/UI-Console-green.svg)
![OOP](https://img.shields.io/badge/Paradigm-OOP-red.svg)
## Overview

Tour Package Management System is a console-based application for managing travel tour packages. Built as a course project. The system provides role-based access (admin/user) with full CRUD operations, search, filtering, and sorting capabilities — all stored in CSV files.

## Features

- **Role-Based Access** — Admin (full CRUD) / User (read-only + search)
- **Package Management** — Add, edit, delete tour packages
- **File Persistence** — Automatic load/save to CSV file
- **Search System** — Search by country, food type, transport, or vacation type
- **Sorting** — Bubble sort by price (ascending)
- **Advanced Filtering** — Filter packages by type, max price, and country with descending price sort
- **Input Validation** — Numeric validation with error recovery
- **Cross-Platform** — Works on any system with C++17 compiler

## Tech Stack

| Technology | Purpose |
|------------|---------|
| C++17 | Core language |
| STL (iostream, fstream, sstream) | I/O and file operations |
| CSV Files | Data persistence |
| Console (ANSI escape codes) | Screen clearing |

## Data Structure

```cpp
struct Package {
    int id;           // Unique identifier
    string type;      // Vacation type (beach, mountain, etc.)
    string country;   // Destination country
    string transport; // Transport mode (plane, bus, etc.)
    int days;         // Trip duration
    string food;      // Meal plan (all-inclusive, breakfast, etc.)
    float price;      // Package cost
};
```

## Quick Start

### Prerequisites

- C++17 compatible compiler (g++, clang++, MSVC)
- No external dependencies

### Compilation and Run
```bash
git clone https://github.com/Timafei-Tratsiak/tour-package-system.git
cd tour-package-system
g++ -std=c++17 main.cpp -o tour_system
./tour_system
```

### Data File Format

Create cours_work_file.txt with the following CSV format:
```csv
1,Beach,Thailand,Plane,7,All-inclusive,850.00
2,Mountains,Switzerland,Train,5,Breakfast,1200.00
3,Culture,Italy,Bus,10,Half-board,950.00
```
## Key Algorithms

### Sorting by Price (Bubble Sort)

- Sorts packages in ascending order by price
- O(n²) complexity — suitable for up to 100 packages

### Filtering by Type, Price & Country

- Filters packages by type, max price, and country
- Sorts filtered results by price (descending)
- Displays most expensive options first

### Search System

- Linear search across multiple fields:
  - Country
  - Food type
  - Transport
  - Package type
- Case-sensitive substring matching

## Screenshots

| Main Menu | Admin Dashboard | Search Results |
|-----------|-----------------|----------------|
| ![Main Menu](screenshots/main_menu.png) | ![Admin Dashboard](screenshots/admin_dashboard.png) | ![Search Result](screenshots/search_results.png) |

## Project Structure
```text
tour-package-system/
├── main.cpp                 # Entry point with all logic
├── cours_work_file.txt      # CSV data storage
└── README.md
```

## Menu Structure

### Main Menu

1. Administrator
2. User
0. Exit

### Admin Menu

1. Show all packages
2. Add package
3. Delete package
4. Edit package
5. Search packages
6. Sort packages by price
7. Filter by type, price & country
0. Exit

### User Menu

1. Show all packages
2. Search packages
3. Sort packages by price
4. Filter by type, price & country
0. Exit

## Input Validation

| Input Type | Validation Rules |
|------------|------------------|
| ID | Positive integer |
| Days | Positive integer |
| Price | Positive float |
| Text fields | Non-empty string (no validation) |

## Performance

| Metric | Value |
|--------|-------|
| Max packages | 100 (configurable) |
| Sort complexity | O(n²) |
| Search complexity | O(n × fields) |
| File load time | < 1 sec for 100 records |

## Test Cases

| Test Case | Expected | Status |
|-----------|----------|--------|
| Add new package | Saved to array + file | ✅ Pass |
| Delete by ID | Removed, array shifts | ✅ Pass |
| Edit existing package | Fields updated | ✅ Pass |
| Search by country | Returns matching packages | ✅ Pass |
| Sort by price | Ascending order | ✅ Pass |
| Filter (type + max price + country) | Descending price order | ✅ Pass |
| Invalid numeric input | Error message, re-prompt | ✅ Pass |

## Author

Timofey Tratsiak (Timafei-Tratsiak)
Student, group 10701224
Faculty of Information Technologies and Robotics, BNTU
📧 timatretiak@gmail.com
