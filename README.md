# 🩸 Emergency Blood & Donor Management System

A console-based Blood & Donor Management System developed using **C Programming**. This project helps manage blood donors, blood stock, hospital information, appointments, and blood usage through a role-based login system.

## 📌 Project Overview

The Emergency Blood & Donor Management System is designed to simplify basic blood bank operations and help users manage donor information and blood availability efficiently.

## ✨ Features

- 🔐 Role-Based Login System
- 👨‍⚕️ Doctor Login
- 👨‍💼 Leader Login
- 🔍 Blood Donor Search
- 🩸 Blood Stock Management
- 🏥 Hospital Information Management
- 📅 Appointment Management
- 📊 Monthly Blood Usage Tracking
- ⚠️ Blood Shortage Prediction
- 💾 File Handling for Data Storage

## 🛠️ Technologies Used

- **Programming Language:** C
- **Compiler:** GCC (MinGW)
- **IDE:** Visual Studio Code
- **Concepts:** Structures, Functions, File Handling, Pointers, Conditional Statements

## 👥 User Roles

| Role | Username |
|---|---|
| Doctor | NINAD |
| Leader | ALPESH |
| Finder | ASMITA |

*Demo login credentials are maintained in the source code. Do not use these credentials in a production system.*

## ⚙️ Installation & Execution

### 1. Clone the Repository

```bash
git clone https://github.com/Ninad9-bot/Emergency-Blood-Donor-System.git
```

### 2. Open Project Folder

```bash
cd Emergency-Blood-Donor-System
```

### 3. Compile the Program

```bash
gcc blood.c -o blood.exe
```

### 4. Run the Program

**Windows PowerShell:**

```powershell
.\blood.exe
```

## 📂 Project Structure

```text
Emergency-Blood-Donor-System/
│
├── blood.c
├── README.md
├── .gitignore
├── donors.txt
├── stock.txt
├── usage.txt
├── host.txt
└── appointments.txt
```

*Data files may be created automatically by the program. The hospital file may require initial sample data.*

## 🎯 Project Objectives

- Manage blood donor records.
- Track blood group availability.
- Maintain hospital and appointment information.
- Monitor blood usage.
- Identify possible blood shortages.

## 🚀 Future Improvements

- Improved data validation.
- Duplicate donor detection.
- Secure authentication.
- Blood group compatibility checking.
- Improved user interface.
- Database integration.

## 👨‍💻 Developer

**Ninad Shityalkar**

GitHub: [@Ninad9-bot](https://github.com/Ninad9-bot)

---

⭐ If you find this project useful, consider giving it a star!
