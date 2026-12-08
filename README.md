**IMPORTANT:** In this repo, a lot of model and service files are not defined yet. If you want to see a complete functioning program, please visit Tazim's repo of this project.  

Tazim's Repository: https://github.com/tazimahmed999/equipment-rental-systemV2/tree/v2/equipment-rental-system_V2/  

# Equipment Rental System

A CLI program to manage rental items and their orders.

![UML Diagram](./docs/imgs/uml-diagram.drawio.png)

## Table of Contents
* [Requirements](#Requirements)
* [Quick Start](#Quick-Start)
* [Scope](#Scope)
  * [Inputs](#Inputs)
  * [Outputs](#Outputs)
  * [Core Features](#Core-Features)
  * [Additional Features](#Additional-Features)
  * [Scheme Tables](#Scheme-Tables)
* [TUI Flow](#TUI-Flow)
* [Scheme Tables](#Scheme-Tables)
* [Sources](#Sources)
* [Future Features](#Future-Features)
* [High-Level Design](#High-Level-Design) (Working...)
* [Low-Level Diagram](#Low-Level-Diagram) (Working...)

## Requirements
- cmake
- C/C++ compiler such as g++

## Quick Start
```
$ cmake -B build # Run only once
$ cmake --build build
$ ./build/equipment-rental-system
```

## Project File Structure
```
src
├── main.cpp
├── controller
│   ├── menus.cpp
│   └── menus.h
├── model
│   ├── Date.cpp
│   ├── Date.h
│   ├── Item.cpp
│   ├── Item.h
│   ├── Order.cpp
│   ├── Order.h
│   ├── Price.cpp
│   └── Price.h
├── service
│   ├── CSVDatabase.h
│   ├── ItemCSVDatabase.cpp
│   ├── ItemCSVDatabase.h
│   ├── OrderCSVDatabase.cpp
│   └── OrderCSVDatabase.h
└── util
    ├── inputUtils.cpp
    └── inputUtils.h
```

## Scope
### Inputs

User typing(integers, double, strings, and lines) & csv files.  

### Outputs

Console output & modified csv files.  

### Core Features
ITEMS
- Adding items ([^1], page 3) ([^2], Step 2: Adding Items)
- Display items ([^2], Step 2: Adding Items)
- Search items ([^2], Step 2: Adding Items)

ORDERS
- Create an order ([^1], page 3) ([^2], Step 5: Create and Manage Your First Order)
- Display orders ([^2])
- Search orders ([^2])

DASHBOARD
- Display order totals ([^1], page 3)
- Display active orders
- Display orders rented-out revenue

### Additional Features
ITEMS
 - Compare items ([^1], page 3)

ORDERS
 - Compare orders ([^1], page 3)

### TUI Flow
Main screen
1. Dashboard
2. Items
3. Orders
4. Exit

#### ITEMS
1. Display Items
2. Create new Item
3. Delete an Item
4. Back

##### Display Items screen  

ID, Name, State, Custody, Price Per Minute, Price Hourly, Price Daily, Price Weekly, Price Monthly  

(Item States examples: Maintenance, Available, Rented Out.)  

##### Create new Item screen  

Name: [The Name]  
Price per minute: [The price]  
Price hourly: [The price]  
Price daily: [The price]  
Price weekly: [The price]  
Price monthly: [The price]  

##### Delete an Item screen  

Item ID to delete: [The Item ID]  

#### ORDERS
1. Display orders
2. Add new order
3. Delete an order
4. Back

##### Display orders screen  

ID, Item Name, Duration, Rent Out Date, Return Date, Customer, Price Rate, Price  

(Applied rate example entry: $100.00/Day)  

##### Add new order screen  

Customer: [The customer]  
Rent out date: [The date]  
Return date: [The date]  
Item ID: [The item ID]  
Price Rate (1. Per minute, 2. Hourly, 3. Daily, 4. Weekly, 5. Monthly): [The number]  

##### Delete an order screen

Order ID to delete: [The order ID]  

#### DASHBOARD
1. Display Summary
2. Back

##### Display summary screen  

Overall Stats  
Active orders---------------------------4  
Past orders---------------------------300  

Overall Stats  
Orders Rented Out ($)-----------$1,496.00  
Orders Completed ($)---------------$32.00  

### Scheme Tables
#### ITEMS
| id(automatic) | name | custody | price_per_minute | price_hourly | price_daily | price_weekly | price_monthly |
| - | - | - | - | - | - | - | - |

#### ORDERS
| order_number(automatic) | customer | rent_out_date | return_date | item_id | rate
| - | - | - | - | - | - |

## Sources
- [16 Steps to Implement Equipment Rental Software](https://www.assetinfinity.com/blog/equipment-rental-rental-asset-tracking-software#step-1-register-rental-assets)
- [Worflow used by RentOut Example](https://ezo.io/ezrentout/docs/get-started-with-ezrentout-the-ez-way-to-manage-rentals/)
- [Console Interface Example using Car Rental System](https://github.com/ayush-saklani/car-rental-system)
- [UML BEST PRACTICE: 5 RULES FOR BETTER UML DIAGRAMS](https://bellekens.com/2012/02/21/uml-best-practice-5-rules-for-better-uml-diagrams/)
- [UML Class Diagram Tutorial](https://www.visual-paradigm.com/guide/uml-unified-modeling-language/uml-class-diagram-tutorial/)
- [UML class diagrams](https://www.drawio.com/docs/diagram-types/uml/class-diagrams/)

## Future Features
- Change the relative paths of headers accross src and reflect in cmakelists instead.
- It would make sense to add a customers table scheme as well as a customer class
- Future item types: Asset Stock, Inventory. Ideally, each item type would have a different table scheme.  

## Footnotes
[^1]: CSCI 272 — Final Capstone Project
[^2]: Get Started with EZRentOut: The EZ Way to Manage Rentals!
