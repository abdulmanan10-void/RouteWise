# RouteWise - Smart Delivery and Route Optimization System

**Course:** DSA-LAB (CL2001 Data Structures Lab)
**Section:** BCS-3C
**Project type:** C++ console application, built with Microsoft Visual Studio

## Team Members

| Roll Number | Name |
|---|---|
| 25F-0702 | Muhammad Hamza Nasir |
| 25F-0507 | Abdul Manan |
| 25F-0807 | Muhammad Ali Shahid |

## Project Overview

RouteWise manages customers and parcels for a delivery company. It dispatches urgent parcels by priority and normal parcels in arrival order, lets the operator undo the last operation, indexes parcels with a BST and an AVL tree, and plans routes on a city road network (reachability, shortest route and minimum connecting roads).

All data structures are written by hand. No STL containers are used. Headers used: `iostream`, `string`, `fstream`, `iomanip`.

## Features

| Module | What it does | Structure used |
|---|---|---|
| 1 | Register customers and parcels, fast lookup by tracking ID | Singly linked lists, hash table with linear probing |
| 2 | Normal deliveries in arrival order, urgent deliveries by priority (ties by arrival order) | Linked-list queue, max heap |
| 3 | Delivery history and undo of the last operation | Doubly linked list, linked-list stack |
| 4 | Parcel index with insert, search and traversals, plus a balanced version | BST, AVL tree |
| 5 | City network: add locations and roads, display it | Adjacency list and adjacency matrix |
| 6 | Reachability and traversal order | BFS (circular queue), DFS (stack) |
| 7 | Shortest delivery route | Dijkstra |
| 8 | Cheapest set of roads connecting all locations | Prim (minimum spanning tree) |
| Extra | Data is saved to text files and reloaded on the next run | `fstream` |

## Source Files

| File | Contents |
|---|---|
| `RouteWise.h` | All class declarations (`#pragma once`) |
| `RouteWise.cpp` | Helper functions, AVL functions, menu text, the integrated `RouteWise` system class, file save/load |
| `RouteWise - Module 1.cpp` | Customer list, parcel list, hash table |
| `RouteWise - Module 2.cpp` | Normal delivery queue, urgent max heap |
| `RouteWise - Module 3.cpp` | Undo stack, delivery history list |
| `RouteWise - Module 4.cpp` | BST, AVL node |
| `RouteWise - Module 5-8.cpp` | Circular queue, stack, Graph (BFS, DFS, Dijkstra, Prim) |
| `main.cpp` | Menu loop |
| `customers.txt`, `parcels.txt`, `network.txt`, `history.txt` | Sample dataset (see below) |

## Build and Run (Visual Studio)

Tested setup: Visual Studio 2019 / 2022 with the "Desktop development with C++" workload. The default C++ standard is fine.

1. Open Visual Studio and choose **Create a new project**.
2. Pick **Empty Project** (C++, Windows, Console) and click Next. Name it `RouteWise` and click Create.
3. In **Solution Explorer**, right-click **Source Files**, choose **Add > Existing Item**, and select all the `.cpp` files: `main.cpp`, `RouteWise.cpp` and the five `RouteWise - Module ... .cpp` files.
4. Right-click **Header Files**, choose **Add > Existing Item**, and select `RouteWise.h`.
5. Copy the four `.txt` files into the **project folder**, the same folder that contains `main.cpp`. (Visual Studio runs the program from this folder, so the program finds the files there. Do not put them in the `Debug` or `x64` output folder.)
6. Press **Ctrl + F5** (Start Without Debugging) to build and run. Pressing F5 also works. If the window closes at once, use Ctrl + F5.
7. Choose **Build > Rebuild Solution** if you want to see the full build output. There should be no errors.

Common problems:

- **"unresolved external symbol"**: one of the `.cpp` files was not added to the project. All seven must be in Source Files.
- **"cannot open include file RouteWise.h"**: `RouteWise.h` must be in the same folder as the `.cpp` files.
- **Demo data does not appear**: the `.txt` files are not in the project folder. Either copy them there or press `19` in the menu to load the demo data.

## Sample Dataset

Four plain-text files in the project folder hold the demo dataset. Fields are separated by `|`.

| File | Format |
|---|---|
| `customers.txt` | `id|name|phone|address` |
| `parcels.txt` | `trackingId|customerId|source|destination|weight|priority|status|urgent|seq` |
| `network.txt` | location count, the location names, then roads as `indexA|indexB|km` (0-based) |
| `history.txt` | one delivered tracking ID per line (empty at the start) |

Status codes: 0 Registered, 1 Pending, 2 In Transit, 3 Delivered.

The demo dataset has 4 customers, parcels 1001-1010, and 8 locations (Warehouse, City Center, University, Hospital, Airport, Railway Station, Industrial Area, Residential Area) joined by 12 roads.

The program loads these files when it starts and saves them after every change and on exit. If the files are missing it starts empty and creates them. Menu option `19` loads the same demo data without the files.

## Menu

1 Register Customer, 2 Register Parcel, 3 Search Parcel, 4 Add Normal Delivery Request, 5 Add Urgent Delivery Request, 6 Process Next Delivery, 7 Mark Parcel as Delivered, 8 Undo Last Operation, 9 Display Pending Deliveries, 10 Display Parcel Records, 11 Display City Network (add location, add road, display, load sample), 12 BFS, 13 DFS, 14 Shortest Route, 15 Minimum Delivery Network (MST), 16 Compare BST and AVL, 17 System Statistics, 18 Exit, 19 Load Demo Data (extra).

## Demo Walkthrough

Start with the sample files in place (or press 19), then:

1. **9** - urgent order is 1002, 1007, 1005, 1009 (priority 9, 9, 8, 7; the tie between 1002 and 1007 goes to the earlier arrival). Normal queue is 1001, 1003, 1004, 1006.
2. **3**, ID `1004` - hash lookup with the number of slots probed.
3. **6** twice - 1002 then 1007 are processed (urgent first). **7**, ID `1002` - marked Delivered and added to history.
4. **8** - undo reverses the delivery (back to In Transit). **8** again undoes the processing of 1007 (back in the heap).
5. **12** and **13** from Warehouse - BFS and DFS orders, with an optional reachability check.
6. **14**, Warehouse (1) to Airport (5) - `Warehouse -> City Center -> University -> Airport`, 18 km.
7. **15** - minimum spanning tree connections, total 30 km.
8. **16** - BST height vs AVL height on the current parcels, then a sorted-ID experiment. For N = 12 the BST has height 12 and the AVL tree has height 4.
9. **17** - counts for every status, structure sizes, hash collisions and tree heights.

## Data Structure and Algorithm Summary

| Structure / algorithm | Used for | Idea |
|---|---|---|
| Singly linked list | Customers, parcel records | Tail pointer gives O(1) add |
| Hash table, linear probing | Tracking ID lookup | `id % capacity`, next free slot on collision, resize above 70% load |
| Linked-list queue | Normal deliveries | First in, first out |
| Max heap | Urgent deliveries | Highest priority at the root, ties broken by arrival number |
| Linked-list stack | Undo | Last operation is undone first |
| Doubly linked list | Delivery history | Remove the last record in O(1) when undoing a delivery |
| BST | Parcel index | Left smaller, right larger; can become unbalanced |
| AVL tree | Balanced parcel index | Rotations keep the height near log2(n) |
| Graph | Road network | Adjacency list for traversal, adjacency matrix for Prim and display |
| BFS | Reachability | Circular queue, level by level |
| DFS | Reachability | Stack, goes deep first |
| Dijkstra | Shortest route | Always finalize the nearest unfinished location |
| Prim | Minimum spanning tree | Grow the tree by the cheapest road to a new location |

## Time Complexity

n = parcels, V = locations, E = roads.

| Operation | Time | Why |
|---|---|---|
| Hash insert / search | O(1) average, O(n) worst | Linear probing; table is resized (x2+1) above 70% load |
| Normal queue enqueue / dequeue | O(1) | Front and rear pointers |
| Urgent heap insert / extract max | O(log n) | Sift up / sift down along the tree height |
| Display urgent list | O(n log n) | Copy the heap and extract every item |
| Undo stack push / pop | O(1) | Work at the top only |
| History add / remove last | O(1) | Doubly linked list with a tail pointer |
| Customer search | O(n) | Linear scan of the list |
| BST insert / search | O(log n) average, O(n) worst | Sorted input makes it a linked list |
| AVL insert / delete / search | O(log n) | Rotations keep the height near log2(n) |
| Tree traversals | O(n) | Every node visited once |
| BFS / DFS | O(V + E) | Adjacency list, every location and road visited once |
| Shortest path (Dijkstra) | O(V^2) | Array scan for the nearest unfinished location |
| MST (Prim) | O(V^2) | Matrix scan |
| Load from files | O(n^2) worst | Normal queue is rebuilt in arrival order by repeated selection |

Space: O(n) for parcels and indexes, O(V + E) for the adjacency list, O(V^2) for the matrix (fixed 50 x 50).

## Design Notes

- Urgent parcels always dispatch before normal ones. Inside the heap the higher priority goes first; equal priorities go in arrival order.
- Undo covers Process Next Delivery and Mark Delivered. The undo stack is not saved, so it is empty after a restart.
- Roads are two-way. Weights are in km and must be positive. The network holds at most 50 locations.
- Malformed lines in the data files are skipped when loading.
- Memory allocated with `new` is released in the destructors.

## Screenshots

Screenshots are in the `screenshots/` folder:

- Parcel registration (option 2)
- Priority dispatching (options 9 and 6)
- Tracking lookup (option 3)
- Route optimization (option 14)

## Possible Future Improvements

- Save the undo stack between runs.
- Export completed deliveries to a report file.
- Draw the road network graphically.
