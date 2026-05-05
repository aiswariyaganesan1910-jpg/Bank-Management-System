# Bank Management System (C++)

A console-based Bank Management System developed using C++, demonstrating core banking operations with Object-Oriented Programming (OOP) and file handling.

---

## Features

* Create Bank Account
* Deposit Money
* Withdraw Money (with balance validation)
* Balance Inquiry
* Delete Account
* Duplicate Account Prevention
* Input Validation (no negative values)

---

## Concepts Used

* Object-Oriented Programming (Classes and Encapsulation)
* File Handling (Binary File Storage)
* Modular Programming
* Input Validation and Error Handling

---

## Project Structure

```bash
Bank-Management-System/
│
├── main.cpp        # Source code
├── account.dat     # Data file (auto-generated)
└── README.md       # Project documentation
```

---

## How to Run

### Step 1: Compile

```bash
g++ main.cpp -o bank
```

### Step 2: Run

```bash
./bank
```

---

## Sample Menu

```
===== BANK MENU =====
1. Create Account
2. Deposit
3. Withdraw
4. Balance Inquiry
5. Delete Account
6. Exit
```

---

## Validation Implemented

* Prevents negative balance during account creation
* Prevents invalid deposit and withdrawal amounts
* Prevents duplicate account numbers

---

## Limitations

* No authentication (PIN/Login)
* No transaction history
* Uses file storage instead of a database
* Console-based interface only

---

## Future Improvements

* Add user authentication (PIN system)
* Implement transaction history
* Upgrade to GUI (Qt/Web)
* Use database for scalability
  
---

## Conclusion

This project simulates basic banking operations and demonstrates the use of C++ OOP concepts and file handling to build a functional and persistent system.
