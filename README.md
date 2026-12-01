# ShopFlow 🛒

A command-line shop management application written in C.

ShopFlow lets you run a small online shop from the terminal: manage products and stock, keep customer records, create and track orders, and view sales statistics.

## Features

- **Products** – add, edit, delete and search products (including multi-criteria search), with low-stock alerts
- **Customers** – manage customer records with address, contact details and loyalty points
- **Orders** – create orders, add or remove items, update status (in progress → shipped → delivered) or cancel, with stock restored automatically
- **Automatic pricing** – 20% VAT, volume discounts from €100, €5.90 shipping (free above €60), and 1 loyalty point per €10 spent
- **Statistics** – total, monthly and yearly revenue, top 5 products, best customers and sales by category

## Build and run

```bash
make
./shopflow
```

Requires `gcc` (C99). Run `make clean` to remove compiled files.

## Project structure

| File | Role |
|------|------|
| `menu.c` | Main menu and navigation |
| `produit.c` | Product management |
| `client.c` | Customer management |
| `commande.c` | Orders and pricing |
| `statistique.c` | Sales statistics |
| `initialisation.c` | Shop setup and demo data |
| `utils.c` | Input helpers |

## What I learned

Modular C programming, structs, dynamic memory with `malloc`/`realloc`, and input validation.
