# Smart Inventory and Billing Management System

A **C++11 console app** for a small shop. A cashier can look up a product, build a cart, and confirm a sale. The program then updates stock, saves an itemized record, and includes the bill in the daily sales report.

[Source code](code.cpp) · [Build and run](#build-and-run) · [Screenshots](#screenshots) · [Test cases](#test-cases)

## Features

- Manage up to 100 products. Search by ID or name.
- Prevent overselling even when the same product appears twice in a cart.
- Apply a discount before calculating tax. Confirm or cancel the bill.
- Save sales to local files and flag products with **5 or fewer units** left.

## Build and run

Choose **Code → Download ZIP** on the repository page and extract the archive. Open a terminal in the folder containing `code.cpp`. You’ll need `g++` with C++11 support. Use a fresh folder for the examples so they don’t change existing records.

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

## Screenshots

![Main menu with eight inventory and billing options](screenshots/main-menu.webp)

### From stock to sale

In this separate example, the shop starts with 10 units of Milk at Rs. 200 each. Selling 4 units with no discount or tax gives a bill of **Rs. 800**. The daily report records the same amount.

| 1. Add product | 2. View stock |
| --- | --- |
| ![Adding Milk at Rs. 200 per unit with 10 units in stock](screenshots/add-product.webp) | ![Inventory showing Milk under product ID 1001](screenshots/view-products.webp) |

| 3. Confirm the bill | 4. Check daily sales |
| --- | --- |
| ![Bill 1 showing four units of Milk at Rs. 200 each, totaling Rs. 800](screenshots/customer-bill.webp) | ![Daily report for 2026-12-26 showing one bill and Rs. 800 in net sales](screenshots/daily-sales.webp) |

## Test cases

These scenarios were checked with GCC 14.2 on Linux. For the stock checks, start with 10 units of Milk at Rs. 200 each in a fresh folder.

| Scenario | Action | Expected result |
| --- | --- | --- |
| Repeat item | Add 4 units, select Milk again and request 7 more. | The program asks for a quantity from 1 to 6. |
| Cancel a bill | Enter 2 at the retry prompt, finish the cart and decline the sale. | All 10 units remain in stock. |
| Confirm a sale | Sell 4 units with zero discount and tax. Confirm and restart in the same folder. | 6 units remain. Option 7 shows one bill for Rs. 800 on the sale date. |
| Filter by date | Restart with a date that has no sales and choose option 7. | The report shows zero bills and Rs. 0.00 in sales. |
| Discount and tax | Follow the [notebook example](#try-a-sample-sale). | The Rs. 20 discount comes before the Rs. 9 tax, giving a total of Rs. 189. |

## How the code works

I built this for my first-semester Programming Fundamentals course. One design choice was to keep the cart separate from the product list. That lets a cashier cancel without having to restore stock.

- [Check the cart](https://github.com/Sakhawat-Ali-7/Projects/blob/94989d9a69b52044c8b146bbc08effafa94ffce3/code.cpp#L439-L458) — subtract units already selected from the available stock.
- [Calculate the bill](https://github.com/Sakhawat-Ali-7/Projects/blob/94989d9a69b52044c8b146bbc08effafa94ffce3/code.cpp#L466-L475) — apply tax to the discounted subtotal.
- [Record a confirmed sale](https://github.com/Sakhawat-Ali-7/Projects/blob/94989d9a69b52044c8b146bbc08effafa94ffce3/code.cpp#L517-L562) — append the bill and line items, reduce the quantities and save the product list.
- [Build a daily report](https://github.com/Sakhawat-Ali-7/Projects/blob/94989d9a69b52044c8b146bbc08effafa94ffce3/code.cpp#L565-L625) — sum only bills matching the date entered at startup.

## Local data files

The program creates these text files in the folder where you run it.

| File | Contents |
| --- | --- |
| `products.txt` | Product IDs, names, prices, and current quantities |
| `bills.txt` | Bill numbers, dates, discounts, taxes, and totals |
| `sales.txt` | Individual items sold on each bill |
| `report_YYYY-MM-DD.txt` | Sales summary for the startup date, generated with option 7 |

## Current limits

This is a single-user learning project. The program accepts a date without checking the calendar, and anyone who runs it can access every menu option. It writes several text files separately, so an interrupted save can leave the files out of sync.

## Author

[Sakhawat Ali](https://github.com/Sakhawat-Ali-7) · BS Computer Science
