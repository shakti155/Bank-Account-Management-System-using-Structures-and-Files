<div align="center">

# Bank Account Management System

**using Structures and Files in C**

Bannari Amman Institute of Technology, Sathyamangalam, Tamil Nadu<br>
Department of Computer Science and Engineering<br>
26GE005 Problem Solving Using C: Mini Project<br>
Academic year 2026–27, Semester I

| No. | Name of the student | Register number |
|:---:|---|---|
| 1 | SHAKTI K | 7376261CS389 |
| 2 | SETHURAMAN J L | 7376261CS386 |

<img src="infographic.png" alt="Bank Account Management System infographic" width="900">

</div>

## Contents

1. [Abstract](#1-abstract)
2. [Introduction](#2-introduction)
3. [System Requirements](#3-system-requirements)
4. [Syllabus Concepts Used](#4-syllabus-concepts-used)
5. [System Design](#5-system-design)
6. [Implementation](#6-implementation)
7. [Testing and Results](#7-testing-and-results)
8. [Conclusion and Future Enhancements](#8-conclusion-and-future-enhancements)
9. [References](#9-references)

## 1. Abstract

This project is a menu-driven bank account system written in C. A user can open accounts, deposit, withdraw, transfer money, search for an account and list every account. Each account is held in a structure and written to a binary file, so records remain after the program closes. The code is divided into functions and checks each input before using it.

## 2. Introduction

### Problem statement

Keeping account records by hand is slow and mistakes in balances are easy to make. A small program is needed that stores accounts, updates balances correctly and refuses invalid transactions.

### Objectives

- To manage accounts through a simple menu.
- To store records permanently in a file.
- To divide the program into reusable functions.
- To prevent duplicate accounts and overdrawn balances.

### Scope and limitations

The program handles amounts in whole rupees for a single user at a time. It has no password protection, no transaction history and no option to delete an account. A single transaction is limited to Rs 1,000,000.

## 3. System Requirements

| Item | Requirement |
|---|---|
| Hardware | Any computer able to run a C compiler |
| Operating system | Windows, Linux or macOS |
| Compiler | GCC (MinGW on Windows) |
| Editor | Code::Blocks or VS Code |
| Version control | Git and GitHub |

## 4. Syllabus Concepts Used

| Concept | Where it is used | Module |
|---|---|:---:|
| Data types and operators | Balance calculations | 1 |
| Decision making and loops | Menu `switch`, `do-while`, validation | 1 |
| Arrays and strings | Holder name, input buffer | 1 |
| Functions | One function per task | 2 |
| Structures and typedef | `Account` | 2 |
| Pointers | Passing records and positions | 2 |
| File handling | `fopen`, `fread`, `fwrite`, `fseek`, `ftell` | 2 |

## 5. System Design

### Data structure

| Member | Type | Description |
|---|---|---|
| `number` | `int` | Account number (1 to 999999) |
| `name` | `char[50]` | Account holder name |
| `balance` | `long` | Balance in rupees |

### Functions

| Function | Purpose |
|---|---|
| `readLine`, `readNumber` | Read and validate input |
| `findAccount`, `askAccount` | Locate and load a record |
| `saveAccount` | Overwrite a record in the file |
| `createAccount` | Add a new account |
| `deposit`, `withdraw` | Change a balance |
| `transferMoney` | Move money between accounts |
| `searchAccount`, `displayAll` | Show account details |
| `main` | Run the menu |

### Algorithm

1. Start.
2. Display the menu and read the choice.
3. If the choice is outside 1 to 7, ask again.
4. If the choice is 7, go to Step 7.
5. Call the function for the choice and check its inputs.
6. Save any change to the file and go to Step 2.
7. Stop.

### Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Show menu]
    B --> C{Choice 1 to 7}
    C -->|1| D[Create account]
    C -->|2| E[Deposit]
    C -->|3| F[Withdraw]
    C -->|4| G[Transfer]
    C -->|5| H[Search]
    C -->|6| I[Display all]
    D & E & F & G & H & I --> B
    C -->|7| J([Exit])
```

## 6. Implementation

### File organisation

Records are stored in `accounts.dat`, which is created when the first account is added. New accounts are appended in `"ab"` mode. To update a balance, the program opens the file in `"rb+"` mode, uses `fseek()` to reach the record and overwrites it.

Source code: [bank_account_system.c](bank_account_system.c)

### How to run

```bash
gcc bank_account_system.c -o bank
```

<details>
<summary>🐧 Linux / macOS</summary>

```bash
./bank
```
</details>

<details>
<summary>🪟 Windows (PowerShell)</summary>

```powershell
.\bank.exe
```
</details>

### User guide

<details>
<summary>1️⃣ Create an account</summary>

Choose `1`, then enter an account number (1 to 999999), the holder name and an opening amount.
</details>

<details>
<summary>2️⃣ Deposit or withdraw</summary>

Choose `2` or `3`, then enter the account number and amount (Rs 1 to 1000000).
</details>

<details>
<summary>3️⃣ Transfer money</summary>

Choose `4`, then enter the sender, the receiver and the amount.
</details>

<details>
<summary>4️⃣ View accounts</summary>

Choose `5` to search for one account or `6` to list all.
</details>

## 7. Testing and Results

Each test started with account 101 (Asha, Rs 5000) and account 102 (Ravi, Rs 2000).

| No. | Test | Input | Expected output | Result |
|:---:|---|---|---|:---:|
| 1 | Create account | 1; 103, Kumar, 500 | Account created successfully | Pass |
| 2 | Duplicate number | 1; 101 | Account number already exists | Pass |
| 3 | Deposit | 2; 101, 1000 | Balance: Rs 6000 | Pass |
| 4 | Withdraw | 3; 101, 500 | Balance: Rs 4500 | Pass |
| 5 | Over-withdrawal | 3; 102, 9000 | Insufficient balance | Pass |
| 6 | Transfer | 4; 101, 102, 1500 | Sender balance: Rs 3500 | Pass |
| 7 | Same account transfer | 4; 101, 101 | Sender and receiver must be different | Pass |
| 8 | Unknown account | 5; 999 | Account not found | Pass |
| 9 | Invalid menu choice | 9 | Enter a whole number from 1 to 7 | Pass |

### Try it yourself

<details>
<summary>What happens if you withdraw more than the balance?</summary>

The program prints `Insufficient balance.` and the balance stays the same.
</details>

<details>
<summary>What happens if you reuse an account number?</summary>

The program prints `Account number already exists.`
</details>

### Screenshots

*Images generated from the output of a test run.*

| Main Menu | Create Account |
|:---:|:---:|
| ![Main Menu](screenshots/menu.png) | ![Create Account](screenshots/create.png) |

| Deposit | Withdraw |
|:---:|:---:|
| ![Deposit](screenshots/deposit.png) | ![Withdraw](screenshots/withdraw.png) |

| Money Transfer | Search Account |
|:---:|:---:|
| ![Money Transfer](screenshots/transfer.png) | ![Search Account](screenshots/search.png) |

<div align="center">

![All accounts](screenshots/display.png)

</div>

## 8. Conclusion and Future Enhancements

The system passed all the listed tests. It gave practice in structures, functions, pointers and binary files.

- [ ] Password login
- [ ] Delete an account
- [ ] Transaction history
- [ ] Support for paise

## 9. References

1. Kernighan, B. W. and Ritchie, D. M., *The C Programming Language*, Prentice Hall, 2nd Edition.
2. Reema Thareja, *Programming in C*, Oxford University Press, 2nd Edition, 2016.
3. [GNU Compiler Collection documentation](https://gcc.gnu.org/onlinedocs/)

## Appendix A: Team Contribution

| Team member | Work done |
|---|---|
| SHAKTI K | Programmer |
| SETHURAMAN J L | Tester |
