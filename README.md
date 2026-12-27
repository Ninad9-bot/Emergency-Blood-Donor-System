# 🩸 Emergency Blood & Donor Management System

A console-based **C programming project** designed to manage blood donors, blood stock, hospital information, appointments, and monthly blood usage.

## 📌 Project Overview

The Emergency Blood & Donor Management System helps manage essential blood bank operations through a simple, menu-driven interface. It supports role-based access and file handling for storing and retrieving records.

## ✨ Features

- **Role-Based Login:** Separate access for Doctor, Leader, and Finder.
- **Donor Management:** Add and view donor details.
- **Blood Stock Management:** Update and check blood availability.
- **Hospital Management:** Find the nearest registered hospital in the same city based on stored distance.
- **Appointment Management:** Book, view, and check appointments.
- **Monthly Usage Tracking:** Record blood usage.
- **Shortage Prediction:** Estimate daily demand using monthly usage data.
- **File Handling:** Store records in text files.
- **Input Validation:** Validate important inputs such as mobile numbers, blood groups, and integers.
- **Console Interface:** Menu-driven interface with colored output.

## 🛠️ Technologies Used

- C Programming
- Structures
- Functions
- File Handling
- Conditional Statements and Loops
- String Handling
- MinGW GCC Compiler

## 👥 User Roles

| Role | Access |
|---|---|
| Doctor | Blood bank and donor-related operations |
| Leader | Management-related operations |
| Finder | Hospital and blood availability-related operations |

*Access to individual operations depends on the permissions implemented in the source code.*

## 📂 Project Structure

```text
Emergency-Blood-Donor-System/
│
├── blood.c
├── README.md
├── donors.txt
├── stock.txt
├── usage.txt
├── host.txt
└── appointments.txt
```

The text files are used to store project records. Some files may be created automatically when the program runs.

## ⚙️ Installation and Setup

### 1. Install MinGW GCC

Install MinGW and configure its `bin` directory in the Windows PATH environment variable.

### 2. Verify GCC Installation

Open PowerShell or the VS Code terminal:

```powershell
gcc --version
```

### 3. Clone the Repository

```powershell
git clone https://github.com/Ninad9-bot/Emergency-Blood-Donor-System.git
```

### 4. Open the Project Folder

```powershell
cd Emergency-Blood-Donor-System
```

### 5. Compile the Program

```powershell
gcc blood.c -o blood.exe
```

### 6. Run the Program

```powershell
.\blood.exe
```

## 🗃️ Data Storage

The application uses text files to maintain records:

| File | Purpose |
|---|---|
| `donors.txt` | Donor information |
| `stock.txt` | Blood stock details |
| `usage.txt` | Monthly blood usage |
| `host.txt` | Hospital information |
| `appointments.txt` | Appointment records |

## 🎯 Project Objectives

- Simplify basic blood bank management.
- Maintain donor and blood stock records.
- Help users identify nearby registered hospitals.
- Manage donor appointments.
- Track monthly blood usage and estimate shortages.
- Demonstrate practical applications of C programming concepts.

## 🔮 Future Enhancements

- Database integration using MySQL.
- Improved authentication and password security.
- Blood group compatibility checking.
- Advanced hospital distance calculation.
- Appointment conflict detection.
- Graphical user interface.
- Automated donor notifications.

## 👨‍💻 Developer

**Ninad Shityalkar**

Computer Science Engineering Student

GitHub: [Ninad9-bot](https://github.com/Ninad9-bot)

---

*This project is developed for academic and educational purposes.*
