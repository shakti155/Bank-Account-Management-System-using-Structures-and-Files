<div align="center">

# 🏦 Bank Account Management System

**Open accounts, move money and keep records, all from the terminal.**

![Bank Account Management System banner](banner.png)

[Features](#-features) • [Run](#-how-to-run) • [Guide](#-user-guide) • [Output](#-sample-output) • [Team](#-team-members)

</div>

---

## 📑 Contents

- [Features](#-features)
- [How to Run](#-how-to-run)
- [Try It Yourself](#-try-it-yourself)
- [Program Flow](#-program-flow)
- [User Guide](#-user-guide)
- [Project Structure](#-project-structure)
- [Sample Output](#-sample-output)
- [Screenshots](#-screenshots)
- [Team Members](#-team-members)

## ✨ Features

- [x] Create account (no duplicate numbers or empty names)
- [x] Deposit and withdraw money
- [x] Transfer money between accounts
- [x] Search an account
- [x] Display all accounts
- [x] Data saved in `accounts.dat`

## 🚀 How to Run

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

## 🧪 Try It Yourself

<details>
<summary>What happens if you withdraw more than the balance?</summary>

The program prints `Insufficient balance.` and the balance stays the same.
</details>

<details>
<summary>What happens if you reuse an account number?</summary>

The program prints `Account number already exists.`
</details>

## 🔄 Program Flow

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

<details>
<summary>🧩 Structure and functions</summary>

```c
typedef struct {
    int number;
    char name[NAME_SIZE];
    long balance;
} Account;
```

| Function | Purpose |
|---|---|
| `readLine`, `readNumber` | Read and validate input |
| `findAccount`, `saveAccount` | Search and update the file |
| `askAccount` | Ask for and load an account |
| `createAccount` | Add a new account |
| `deposit`, `withdraw` | Change the balance |
| `transferMoney` | Move money between accounts |
| `searchAccount`, `displayAll` | Show details |
</details>

## 📖 User Guide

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

## 📁 Project Structure

```
├── bank_account_system.c   # Source code
├── README.md               # Documentation
├── banner.png              # Header image
└── screenshots/            # Output images
```

> **Note:** `accounts.dat` is created when you add your first account.

## 🔮 Future Enhancements

- [ ] Password login
- [ ] Delete an account
- [ ] Transaction history

## 🖥 Sample Output

<details>
<summary>Display all accounts</summary>

```
ACC NO     NAME                      BALANCE (Rs)
-------------------------------------------------
101        Asha                              3500
102        Ravi                              3500
```
</details>

## 📸 Screenshots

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

## 👥 Team Members

| Name | Role |
|---|---|
| SHAKTI K | Programmer |
| SETHURAMAN J L | Tester |
