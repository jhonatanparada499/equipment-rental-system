# Equipment Rental System

## Table of Contents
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
* [High-Level Design](#High-Level-Design)
* [Low-Level Diagram](#Low-Level-Diagram)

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
1. Assets
2. Back

| Assets screen |
| :--- |
|
1. Display assets
2. Create new asset
3. Delete an asset
4. Back
|

- Display assets screen  

ID, Name, State, Custody, Price Per Minute, Price Hourly, Price Daily, Price Weekly, Price Monthly  

(Asset States examples: Maintenance, Available, Rented Out.)  

- Create new asset screen  

Name: [The Name]  
Price per minute: [The price]  
Price hourly: [The price]  
Price daily: [The price]  
Price weekly: [The price]  
Price monthly: [The price]  

- Delete an asset screen  

Asset ID to delete: [The asset ID]  

#### ORDERS
1. Display orders
2. Add new order
3. Delete an order
4. Back

- Display orders screen  

ID, Item Name, Duration, Rent Out Date, Return Date, Customer, Price Rate, Price  

(Applied rate example entry: $100.00/Day)  

- Add new order screen  

Customer: [The customer]  
Rent out date: [The date]  
Return date: [The date]  
Item ID: [The item ID]  
Price Rate (1. Per minute, 2. Hourly, 3. Daily, 4. Weekly, 5. Monthly): [The number]  

- Delete an order screen

Order ID to delete: [The order ID]  

#### DASHBOARD
1. Display Summary
2. Back

- Display summary screen  

Overall Stats  
Active orders                           4  
Past orders                           300  

Overall Stats  
Orders Rented Out ($)           $1,496.00  
Orders Completed ($)               $32.00  

### Scheme Tables
#### ITEMS
| id(automatic) | name | custody | price_per_minute | price_hourly | price_daily | price_weekly | price_monthly |
| - | - | - | - | - | - | - | - |

#### ORDERS
| id(automatic) | customer | rent_out_date | return_date | item | rate
| - | - | - | - | - | - |

## Sources
- [16 Steps to Implement Equipment Rental Software](https://www.assetinfinity.com/blog/equipment-rental-rental-asset-tracking-software#step-1-register-rental-assets)
- [Worflow used by RentOut Example](https://ezo.io/ezrentout/docs/get-started-with-ezrentout-the-ez-way-to-manage-rentals/)
- [Console Interface Example using Car Rental System](https://github.com/ayush-saklani/car-rental-system)
- [UML BEST PRACTICE: 5 RULES FOR BETTER UML DIAGRAMS](https://bellekens.com/2012/02/21/uml-best-practice-5-rules-for-better-uml-diagrams/)
- [UML Class Diagram Tutorial](https://www.visual-paradigm.com/guide/uml-unified-modeling-language/uml-class-diagram-tutorial/)
## Future Features
- It would make sense to add a customers table scheme as well as a customer class
- Future item types: Asset Stock, Inventory. Ideally, each item type would have a different table scheme.  

<fieldset>
  <legend>Box Title</legend>
  Text inside a native HTML border box.
  Text inside a native HTML border box.
  Text inside a native HTML border box.
</fieldset>

## Footnotes
[^1]: CSCI 272 — Final Capstone Project
[^2]: Get Started with EZRentOut: The EZ Way to Manage Rentals!
