# Inventory Management System

A console-based Inventory Management System written in C++. The project demonstrates the application of core Object-Oriented Programming (OOP) concepts, including inheritance and polymorphism, to manage various types of products efficiently.

## Features

- **Role-Based Access Control**:
  - **Admin**: Full access (Add, View, Update, Remove, Search, Sort, Generate/Print Report).
  - **Manager**: Limited access (Add, View).
  - **Viewer**: Read-only access (View, Search).
- **Product Categories**: Supports standard products, Dairy Products (with expiry dates), and Electronic Products (with warranty periods).
- **Inventory Management**: Add, update, remove, and search products by ID.
- **Sorting**: Sort products by ID, Price, or Quantity.
- **Report Generation**: Automatically generate and print inventory reports to a file (`Report.txt`).

## Credentials

- **Admin**: Username: `admin` | Password: `admin123`
- **Manager**: Username: `manager` | Password: `manager123`
- **Viewer**: Username: `viewer` | Password: `viewer123`

## Project Structure

- `src/`: Contains the C++ source code (`Project_Final_3.0.cpp`).
- `docs/`: Contains the written project report document.

## How to Run

1. Clone the repository.
2. Compile the C++ program using a standard C++ compiler (e.g., g++):
   ```bash
   g++ src/Project_Final_3.0.cpp -o InventorySystem
   ```
3. Run the compiled executable:
   ```bash
   ./InventorySystem
   ```
