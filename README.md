# Smart Inventory and Billing Management System

A C++ console application for managing a small shop's stock and sales. When you confirm a bill, the program records the sale and updates the available quantity of each product.

I built this as my first semester Programming Fundamentals project to practice C++ functions, arrays, structures, and file handling.

## Features

- Add, view, update, and delete products. Search by ID or name.
- Add multiple items to a bill and check the available stock before each sale.
- Apply a discount, then calculate tax on the discounted amount.
- View a daily sales report or list products with **5 or fewer units** left.

## Build and run

Open the folder containing [code.cpp](code.cpp) in a terminal. The commands below use `g++` with C++11 support.

**Windows (PowerShell)**

```powershell
g++ -std=c++11 code.cpp -o inventory.exe
.\inventory.exe
```

**Linux or macOS**

```bash
g++ -std=c++11 code.cpp -o inventory
./inventory
```

## Try a sample sale

1. Enter a date such as `2026-12-26` when the program starts.
2. Choose **1 — Add Product**. Enter `Notebook`, a price of `100`, and a quantity of `10`. Note the generated product ID.
3. Choose **6 — Generate Bill**. Enter the product ID, then enter `2` for the quantity. Enter `0` at the next product ID prompt to finish.
4. Enter `10` for the discount percentage and `5` for the tax percentage.

| Bill item | Amount (Rs.) |
| --- | ---: |
| 2 notebooks × 100 | 200.00 |
| Discount (10%) | −20.00 |
| Tax (5% of 180) | +9.00 |
| **Total** | **189.00** |

Enter `y` to confirm the sale. Choose **2 — View Products** to verify that **8 notebooks** remain. Restart the program from the same folder to check that the stock was saved.

## Local data files

The program creates these text files in the folder where you run it.

| File | Contents |
| --- | --- |
| `products.txt` | Product IDs, names, prices, and current quantities |
| `bills.txt` | Bill numbers, dates, discounts, taxes, and totals |
| `sales.txt` | Individual items sold on each bill |
| `report_YYYY-MM-DD.txt` | Sales summary for the startup date, generated with option 7 |

## Current limits

The program stores up to 100 products. It uses a manually entered date and has no user accounts. Anyone who runs it can access all menu options.

## Author

[Sakhawat Ali](https://github.com/Sakhawat-Ali-7) · BS Computer Science
