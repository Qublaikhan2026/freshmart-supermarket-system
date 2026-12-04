# FreshMart — Supermarket Management System (Web Extension)

**Course:** Object-Oriented Programming (CS-304)  
**Group Number:** 08  
**Supervised by:** Muhammad Umer Farooq  
**Submission Date:** December 14, 2026  

### Group Members
* **Qublai Khan** (`26-cuvas-0005`) — Group Leader
* **M. Uzair Tariq** (`26-cuvas-0014`)
* **M. Zulqarnain** (`26-cuvas-0015`)

---

## Project Overview
login id : 123
admin login : 123
This web application (**FreshMart**) is a browser-based implementation of our C++ OOP Supermarket Management System. It solves traditional store checkout errors, manual stock mismanagement, and delayed billing by automating inventory updates and separating cashier and admin privileges.

## How C++ OOP Concepts Map to This Website
* **Encapsulation & Access Control:** Just like `private` and `public` access specifiers in C++, the system restricts sensitive operations. Cashiers can only search products and generate bills, while adding, editing, restocking, or deleting products is locked behind Admin authentication.
* **Abstraction:** Complex inventory calculations, discount logic, expiry checks, and database syncing are hidden behind a clean, simple user interface for the cashier.
* **Modularity:** The application is divided into independent functional modules: Authentication Gate, Product & Inventory Manager, Billing Cart, Expiry Tracker, and Sales Analytics Dashboard.
* **Data Persistence (File Handling → Cloud & Local Storage):** Replacing C++ `.txt`/`.dat` file handling, this web version uses **Firebase Firestore** for real-time cloud synchronization, with an automatic **Browser LocalStorage** fallback so inventory data is never lost even offline.

## How the Website Works (Step-by-Step Workflow)
1. **System Unlock (Security Gate):** When the site opens, a startup login screen requires a valid operator ID to unlock the dashboard.
2. **Cashier Mode (Default):**
   * Search products by name/ID or scan barcodes using a scanner/keyboard input.
   * Add items to the current bill (the system automatically prevents adding more items than available in stock).
   * Apply percentage discounts, choose payment method (**Cash** or **Card**), and generate a printable receipt (`INV-XXXXXX`).
   * Upon payment, product stock quantities automatically deduct in real time.
3. **Admin Mode:**
   * Logging in with the admin password unlocks full inventory controls: adding new products (with ID, price, quantity, expiry date, and barcode), updating prices, restocking items, and deleting products.
   * **Expiry & Low-Stock Alerts:** Automatically flags items with 5 or fewer units left and highlights products expiring within 30 days.
   * **Sales Dashboard:** Tracks total revenue, bill count, average bill value, Cash vs. Card split, and a 7-day sales bar chart.

## Technologies Used
* **Frontend:** HTML5, CSS3 (Responsive + Dark/Light Mode), Vanilla JavaScript (ES6+)
* **Database:** Firebase Firestore (with LocalStorage offline fallback)
* **Core Reference:** C++ Object-Oriented Programming
