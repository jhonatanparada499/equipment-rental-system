# Equipment Rental System

## Table of Contents
* [Scope](#Scope)
  * Inputs
  * Outputs
  * Core Features
  * Additional Features
  * Scheme Tables
* [Sources](#Sources)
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
- Display items totals
- Display active orders
- Display orders rented-out revenue

### Additional Features
- ITEMS
  - Compare items ([^1], page 3)

- ORDERS
  - Compare orders ([^1], page 3)

### Scheme Tables
#### ITEMS

Item types: Assets, (future: Asset Stock, Inventory). Ideally, each item type would have a different table scheme.  

Asset
| ID(AUTOMATIC) | Name | State | Custody | Price_Per_Minute | Price_Hourly | Price_Daily | Price_Weekly | Price_Monthly |
| - | - | - | - | - | - |- | - | - |

States: Maintenance, Available, Rented Out.

#### ORDERS

## Sources
- [16 Steps to Implement Equipment Rental Software](https://www.assetinfinity.com/blog/equipment-rental-rental-asset-tracking-software#step-1-register-rental-assets)
- [Worflow used by RentOut Example](https://ezo.io/ezrentout/docs/get-started-with-ezrentout-the-ez-way-to-manage-rentals/)
- [Console Interface Example using Car Rental System](https://github.com/ayush-saklani/car-rental-system)
- [UML BEST PRACTICE: 5 RULES FOR BETTER UML DIAGRAMS](https://bellekens.com/2012/02/21/uml-best-practice-5-rules-for-better-uml-diagrams/)
- [UML Class Diagram Tutorial](https://www.visual-paradigm.com/guide/uml-unified-modeling-language/uml-class-diagram-tutorial/)
### TUI draft
#### ITEMS
Main screen
1. Dashboard
2. Items
3. Orders

Items screen
1. Assets
2. Back

Assets screen
1. Display assets
2. Create new asset
3. Edit existing asset
4. Back

#### ORDERS
1. Add order
2. Display orders
3. Back

#### DASHBOARD
1. Display Summary
2. Back

## Footnotes
[^1]: CSCI 272 — Final Capstone Project
[^2]: Get Started with EZRentOut: The EZ Way to Manage Rentals!
