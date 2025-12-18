# Marketplace Management System

A robust, role-based e-commerce platform developed in C++ using Qt for the CS3307 Software 
Engineering course. The application supports buyers, sellers, and admins, each with distinct
permissions and interfaces.

---

## Project Overview

This system replicates an online marketplace experience with:
- **Secure login/registration**
- **Product browsing & filtering**
- **Shopping cart & order management**
- **Seller inventory tools**
- **Admin-level user and product control**
- **Sales analytics dashboard**

Built from scratch to practice real-world software engineering principles, including layered 
architecture, modular design, task tracking in Jira, and version control with Git.

---

## Build & Run Instructions

### Requirements
- Qt 5.15+ or Qt 6.x
- C++17 or newer
- SQLite (bundled with Qt)
- `qmake` or `CMake`


## Default Admin Credentials

To access the Admin Dashboard, use the following credentials:

- **Email**: `admin@marketplace.com`
- **Password**: `admin123`

> This default admin account is auto-created when the database 
is initialized for the first time. You can modify or delete 
it via the admin dashboard once logged in.


### Steps to Build (using qmake)

```bash
qmake
make
./MarketplaceApp
