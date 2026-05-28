# 🏦 ATM Management System | C++ Console Banking Application

A fully interactive ATM simulation system developed in C++ that replicates core banking operations through a professional console-based environment.

This project was designed using modular programming concepts, file handling, structured data management, reusable transaction logic, and user validation mechanisms to simulate a realistic ATM workflow experience.

The system focuses on building scalable programming habits and writing maintainable code rather than only producing a working console application.

---

# ✨ Project Highlights

✔ Secure Login System
✔ Quick Withdraw Operations
✔ Normal Withdraw with Validation
✔ Deposit System
✔ Balance Inquiry
✔ Persistent File Storage
✔ Modular Architecture
✔ Reusable Transaction Logic
✔ Structured Data Management
✔ Interactive Console UI
✔ Input Validation & Error Handling

---

# 📌 Project Overview

This ATM System allows clients to log in using their account credentials and perform multiple banking operations securely through a console interface.

The project stores client data inside text files and dynamically updates balances after every transaction.

The application was built with emphasis on:

* Clean Code Practices
* Reusability
* Separation of Concerns
* Maintainability
* Structured Logic Flow
* User Experience inside Console Applications

---

# 🔐 Authentication System

The system includes a secure login mechanism that validates:

* Account Number
* PIN Code

Features:

* Invalid credential detection
* Continuous retry until successful login
* Client data loading from file storage

---

# 💳 Banking Operations

## ⚡ Quick Withdraw

Provides fast predefined withdrawal options:

| Option | Amount |
| ------ | ------ |
| 1      | 20     |
| 2      | 50     |
| 3      | 100    |
| 4      | 200    |
| 5      | 400    |
| 6      | 600    |
| 7      | 800    |
| 8      | 1000   |

### Includes:

* Balance validation
* Transaction confirmation
* Automatic balance update
* File synchronization

---

## 💵 Normal Withdraw

Allows the client to:

* Withdraw custom amounts
* Validate amounts divisible by 5
* Prevent overdrawing

The system ensures transaction safety before processing withdrawals.

---

## 💰 Deposit System

Clients can:

* Deposit any positive amount
* Confirm transactions before processing
* Instantly update account balance

---

## 📊 Balance Inquiry

Displays the current balance directly from the active client session.

---

# 🗂 File Handling & Data Persistence

The project uses text files as a lightweight database system.

## Features:

* Read client records from files
* Convert records into structured objects
* Save updated balances
* Maintain persistent client data

---

# 🧠 Data Structure Design

The application uses structured client records through:

```cpp id="d4yyv0"
struct stClient
```

Containing:

* Account Number
* PIN Code
* Client Name
* Phone Number
* Account Balance

This improves:

* Data organization
* Readability
* Scalability

---

# ⚙️ Programming Concepts Applied

## 🔹 Modular Programming

The entire system is divided into independent reusable functions.

## 🔹 Reusable Logic

Shared transaction logic was reused across multiple operations to reduce code duplication.

## 🔹 Validation Techniques

The system validates:

* Menu choices
* Withdrawal conditions
* Positive deposit amounts
* Login credentials

## 🔹 State Management

Tracks the currently logged-in client using a global active session object.

## 🔹 File Processing

Uses:

* `fstream`
* Record parsing
* Data serialization/deserialization

---

# 🧩 System Architecture

The project is logically separated into layers:

## Authentication Layer

Handles:

* Login
* Credential validation

## Transaction Layer

Handles:

* Deposits
* Withdrawals
* Balance operations

## File Management Layer

Handles:

* Loading data
* Saving updates
* Record conversion

## UI Layer

Handles:

* Menus
* User interaction
* Console navigation

---

# 📁 Example Client Record

Example inside `Clients.txt`

```txt id="9qxy7g"
A150#//#1234#//#Mohammad Hamdan#//#079XXXXXXX#//#2500
```

---

# 🖥 Console Interface

The system includes multiple interactive screens:

* Login Screen
* ATM Main Menu
* Quick Withdraw Screen
* Normal Withdraw Screen
* Deposit Screen
* Balance Inquiry Screen

Designed for smooth navigation and realistic ATM interaction.

---

# 🚀 Future Improvements

Possible future upgrades include:

* OOP Refactoring
* Database Integration (SQL)
* Transaction History
* Money Transfer Between Clients
* Admin Dashboard
* PIN Code Encryption
* GUI/Desktop Version
* API Integration
* Multi-user Sessions
* Audit Logging System

---

# 📚 Technologies Used

| Technology        | Purpose              |
| ----------------- | -------------------- |
| C++               | Core Development     |
| fstream           | File Handling        |
| vector            | Dynamic Data Storage |
| struct            | Client Data Modeling |
| enum              | Menu Management      |
| Modular Functions | System Organization  |

---

# 🎯 Learning Outcomes

Through this project, the following software engineering concepts were practiced:

* Problem Solving
* System Design Thinking
* Clean Code Principles
* Data Persistence
* Console Application Development
* Functional Decomposition
* Reusable Architecture
* Validation & Error Handling

---

# 📸 Screenshots

You can add screenshots here later:

* Login Screen
* Main Menu
* Deposit Operations
* Withdraw Operations
* Balance Inquiry

---

# 👨‍💻 Developer

## Mohammad Hamdan

Computer Information Systems Student passionate about:

* Software Engineering
* Backend Development
* System Design
* Problem Solving
* Building Real-World Applications

---

# ⭐ Final Note

This project represents more than a simple console application.

It reflects a practical implementation of software engineering fundamentals including modularity, reusable logic, validation, file persistence, and structured program design using C++.
