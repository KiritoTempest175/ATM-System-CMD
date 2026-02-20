# 🏧 ATM System — Command Line Simulator

A fully functional **Automated Teller Machine (ATM)** simulator built in **C++** as a university project for **Programming Fundamentals** at the **National University of Technology**.

---

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [How It Works](#how-it-works)
- [Getting Started](#getting-started)
- [Usage Guide](#usage-guide)
- [Data Storage](#data-storage)
- [Team Members](#team-members)
- [License](#license)

---

## 🔍 Overview

This project simulates a real-world ATM experience through a **command-line interface**. Users can register/login, withdraw cash in multiple denominations (PKR 500, 1000, 5000), deposit funds, check their balance, and view transaction history — all from the terminal. Account data and transaction records are persisted across sessions using local text files.

---

## ✨ Features

| Feature                  | Description                                                                 |
|--------------------------|-----------------------------------------------------------------------------|
| **User Authentication**  | First-time registration with username & password; auto-login on return      |
| **PIN Verification**     | 3-attempt login with account number & PIN before lockout                    |
| **Cash Withdrawal**      | Withdraw in selectable denominations: Rs. 5000, 1000, or 500 notes         |
| **Cash Deposit**         | Deposit any positive amount into the account                                |
| **Balance Inquiry**      | View current account balance at any time                                    |
| **Transaction History**  | Separate logs for withdrawal and deposit transactions                       |
| **Receipt Generation**   | On-screen receipt with date/time after each transaction                     |
| **Persistent Storage**   | Balance, credentials, and receipts saved to text files between sessions     |
| **Splash Screen**        | Branded start screen with university name                                  |

---

## 📁 Project Structure

```
PF project/
│
├── ATM System new.cpp    # Main source code (single-file application)
├── ATM System new.exe    # Pre-compiled Windows executable
├── Atm-report.docx       # Project report document
│
├── user.txt              # Stores username & password credentials
├── account.txt           # Stores current account balance
├── receipt.txt           # Stores last withdrawal transaction receipt
├── deposit.txt           # Stores last deposit transaction receipt
│
└── README.md             # This file
```

---

## ⚙️ How It Works

### Application Flow

```
Start Screen → Team Info → Load Balance → Login/Register
                                              │
                                    ┌─────────┴──────────┐
                                    │  PIN Verification   │
                                    │  (3 attempts max)   │
                                    └─────────┬──────────┘
                                              │
                                     ╔════════╧════════╗
                                     ║   MAIN MENU     ║
                                     ╠═════════════════╣
                                     ║ 1. Withdrawal   ║
                                     ║ 2. Deposit      ║
                                     ║ 3. Balance      ║
                                     ║ 4. History      ║
                                     ║ 5. Exit         ║
                                     ╚═════════════════╝
```

### Core Functions

| Function                 | Purpose                                                    |
|--------------------------|------------------------------------------------------------|
| `main()`                 | Entry point — handles splash screen, login, and auth loop  |
| `user1()`                | Loads existing credentials or registers a new user         |
| `load_balance()`         | Reads saved balance from `account.txt` (default: 1,000,000)|
| `save_balance()`         | Writes current balance to `account.txt`                    |
| `options()`              | Displays the main ATM menu and routes user input           |
| `showMenu()`             | Withdrawal sub-menu                                        |
| `withdrawCash()`         | Processes withdrawal with denomination selection           |
| `deposit()`              | Processes deposit and updates balance                      |
| `deposit_menu()`         | Deposit sub-menu                                           |
| `balance_inquiry()`      | Displays current balance                                   |
| `transection_menu()`     | Transaction history sub-menu                               |
| `transection_history_w()`| Reads & displays withdrawal history from `receipt.txt`     |
| `transection_history_d()`| Reads & displays deposit history from `deposit.txt`        |
| `receipt()`              | Prints on-screen receipt after withdrawal                  |
| `deposit_receipt()`      | Prints on-screen receipt after deposit                     |
| `save_receipt()`         | Saves withdrawal receipt to `receipt.txt`                  |
| `deposit_save()`         | Saves deposit receipt to `deposit.txt`                     |
| `logTransaction()`       | Logs transaction details to the console                    |
| `start_screen()`         | Displays the ATM branded splash screen                     |
| `registration_no()`      | Displays team member information                           |

---

## 🚀 Getting Started

### Prerequisites

- **OS:** Windows (uses `conio.h` and `system("cls")`)
- **Compiler:** Any C++ compiler (g++, MSVC, MinGW, etc.)

### Compilation

```bash
g++ "ATM System new.cpp" -o ATM.exe
```

### Run

```bash
./ATM.exe
```

Or simply double-click the pre-compiled `ATM System new.exe`.

---

## 📖 Usage Guide

### First-Time Setup

1. Launch the application — you'll see the **ATM splash screen**
2. Press any key to view the **team information** screen
3. Since no credentials exist yet, you'll be prompted to **register**:
   - Enter a **username** (this acts as your Account Number)
   - Enter a **password** (this acts as your PIN)
4. Your credentials are saved to `user.txt`
5. Your initial balance is set to **Rs. 1,000,000**

### Logging In (Returning Users)

1. Launch the application
2. Enter your **Account Number** (username) and **PIN** (password)
3. You get **3 attempts** — after that, the system locks you out

### Withdrawing Cash

1. Select **Option 1** from the main menu
2. Select **Option 1** again from the withdrawal sub-menu
3. Enter the **withdrawal amount**
4. Choose a **note denomination**:
   - `1` → Rs. 5000 notes
   - `2` → Rs. 1000 notes
   - `3` → Rs. 500 notes
5. If the amount is evenly divisible by the chosen denomination, the withdrawal succeeds
6. Optionally print a **receipt** (press `Y`)

### Depositing Cash

1. Select **Option 2** from the main menu
2. Select **Option 1** from the deposit sub-menu
3. Enter the **deposit amount** (must be greater than 0)
4. Optionally print a **receipt**

### Checking Balance

1. Select **Option 3** from the main menu
2. Select **Option 1** to view your current balance

### Viewing Transaction History

1. Select **Option 4** from the main menu
2. Choose:
   - `1` → View **withdrawal** history
   - `2` → View **deposit** history

---

## 💾 Data Storage

All data is stored in plain text files in the same directory as the executable:

| File           | Contents                                          | Format                    |
|----------------|---------------------------------------------------|---------------------------|
| `user.txt`     | Username and password                             | `username password`       |
| `account.txt`  | Current account balance                           | Single numeric value      |
| `receipt.txt`  | Last withdrawal transaction details               | Formatted text receipt    |
| `deposit.txt`  | Last deposit transaction details                  | Formatted text receipt    |

> **Note:** Transaction history files (`receipt.txt`, `deposit.txt`) are **overwritten** each time a new transaction occurs, so only the most recent transaction is stored.

---

## 👥 Team Members

| Name                     | Registration No. |
|--------------------------|------------------|
| Muhammad Mobeen           | F24607066        |
| Muhammad Huzaifa Zaman    | F24607096        |
| Sohaib Shahid             | F24607099        |
| Mohammad Ali Shah         | F24607060        |
| Muhammad Usman            | F24607094        |

**Institution:** National University of Technology  
**Course:** Programming Fundamentals

---

## 🛠️ Built With

- **Language:** C++ (Standard C++)
- **Libraries:** `<iostream>`, `<fstream>`, `<iomanip>`, `<conio.h>`
- **Platform:** Windows Console Application
- **IDE:** Compatible with any C++ IDE (CLion, Visual Studio, Code::Blocks, Dev-C++, etc.)

---

## 📄 License

This project is developed as a university assignment and is available for educational purposes.

---

<p align="center">
  <b>⭐ If you found this project helpful, feel free to star the repository! ⭐</b>
</p>
