# **CL2001 – DATA STRUCTURES LAB**

# **PROJECT REPORT**

# **ParcelPath**

# **Smart Delivery and Route Optimization System**

# 

# **Submitted To:** Sir Zaki Akram

# **Submitted By:**

# 1.Aania Noor             25F-3027

# 2.Tehreem Zahra          25F-3056

# 3.Anoosha Chaudhary      25F-5044

# **Semester:**  3RD

# **Section:** BSE-3A

# **Course Code:** CL2001

# **Course Title:** Data Structures Lab

# 

# 

# 

# **1.Problem Statement**



# Managing courier operations involves handling customers, parcels, delivery requests, and locations. Manual management becomes difficult as deliveries increase. ParcelPath solves these problems using C++ data structures and algorithms.

# 

# **2.Project Objectives**



# •Develop a courier management system using C++.

# •Manage customer and parcel records.

# •Handle normal and urgent deliveries.

# •Provide efficient parcel searching.

# •Maintain delivery history and undo operations.

# •Implement graph traversal and route optimization.

# •Calculate shortest paths and MST.

# 

# 

# **3.Project Scope**



# 3.1 Customer Management

# Register and manage customer information.

# 3.2 Parcel Management

# Register parcels and search using tracking IDs.

# 3.3 Delivery Management

# Manage normal and urgent delivery requests.

# 3.4 Delivery History and Undo

# Maintain delivery records and support undo operations.

# 3.5 Route Management

# Manage locations, roads, and delivery routes using graphs.

# 

# **4.Tools and Technologies**



# 4.1 Programming Language

# C++ is used to develop the system.

# 4.2 IDE

# Visual Studio is used to write, compile, and debug the program.

# 4.3 Data Structures

# Linked Lists, Queues, Stacks, BST, AVL Trees, Heaps, Graphs, and Hash Tables.

# 4.4 Algorithms

# Searching, BFS, DFS, shortest path, and MST algorithms.

# 

# 

# **5.System Design**



# Describes the overall structure and working of the ParcelPath system.



# 5.1 System Architecture

# The system follows a modular design in which each module performs a specific task.



# 5.2 Main Modules



# 1.Customer Management

# 2.Parcel Management

# 3.Delivery Requests

# 4.Priority Delivery

# 5.Delivery History

# 6.Undo Operations

# 7.Route Management

# 8.Shortest Path

# 9.Minimum Spanning Tree





# 5.3 System Workflow



# 1.Start the application.

# 2.Display the main menu.

# 3.Select an operation.

# 4.Process the request.

# 5.Update records.

# 6.Display results.

# 7.Continue or exit.

# 

# **6.Data Structures Used**



* # Linked List

# Manages customer and parcel records dynamically.

* # Queue

# Manages normal delivery requests using FIFO.

* # Stack

# Maintains delivery history and supports undo using LIFO.

* # Binary Search Tree (BST)

# Organizes records for efficient searching.

* # AVL Tree

# Maintains balanced data for efficient operations.

* # Heap

# Manages urgent deliveries according to priority.

* # Graph

# Represents delivery locations and connecting roads.

* # Hash Table

# Provides efficient parcel searching using tracking IDs.

# 

# 

# **7.Algorithms Used**



* # Linear Search

# Searches records one by one.

* # Binary Search

# Searches data efficiently in sorted records.

* # BFS (Breadth First Search)

# Traverses graph level by level.

* # DFS (Depth First Search)

# Traverses graph by exploring deeper paths.

* # Dijkstra's Algorithm

# Finds the shortest path between locations.

* # Prim's Algorithm

# Generates a Minimum Spanning Tree (MST).

# 

# **8. Functional Requirements**



# • Register customers and parcels.

# • Search parcel records.

# • Manage normal and urgent deliveries.

# • Maintain delivery history.

# • Support undo operations.

# • Display delivery routes.

# • Calculate shortest paths.

# 

# **9. Non-Functional Requirements**



# • Easy-to-use interface.

# • Efficient data management.

# • Reliable operations.

# • Accurate results.

# • Organized code structure.

# 

# 

# **10. Advantages of the System**



# •Reduces manual work.

# •Organizes delivery records.

# •Improves searching efficiency.

# •Manages urgent deliveries.

# •Supports route optimization.

# 

# 

# **11.Work Distribution:**







# Anoosha	  25F-5044	MODULE  1,2,3

# Aania	  25F-3027	MODULE  5,6,7

# Tehreem	  25F-3056	MODULE  4,8,TESTING,REPORT

# 

# 

# **12. Conclusion**

# 

# ParcelPath demonstrates the practical use of Data Structures and Algorithms in courier management. It combines different data structures and algorithms to manage customers, parcels, deliveries, and routes efficiently.

# 

# 

# **14.SCREEN SHOTS:**

# 

# MAIN MENUE

# 

# &#x20;

# 

# 1.Customer Registration

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 2.Parcel Registration

# &#x20;

# 

# 

# 

# 

# &#x09;

# 

# 

# 

# 

# 

# 

# 

# 3.Parcel Searching

# 

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 4.Normal Delivery Request

# 

# 

# &#x20;

# 

# 

# 

# &#x09;

# 

# 

# 

# 

# 

# 

# 

# 

# 5.Urgent Delivery Request

# 

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 6.Process next Delivery

# 

# 

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 7.Mark Parcel as Delivered

# 

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 8.Undo Last Operation

# 

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 9\.	Display Pending Deliveries

# 

# 

# &#x20;

# 

# 10.Display Parcel Records

# &#x20;

# 

# 

# 

# 

# 

# 11.Display / Manage City Network

# 

# 

# &#x20;

# 

# 

# 

# 

# 12.BFS Network Traversal

# &#x20;

# 13.DFS Network Traversal

# &#x20;

# 14.Find Shortest Delivery Route

# 

# &#x20;

# 

# 

# 

# 

# 

# 15.Generate Minimum Delivery Network

# 

# 

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 16.Compare BST and AVL Performance

# 

# 

# &#x20;

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 

# 17.Display System Statistics

# 

# &#x20;

# 

# 

# 

# 

# 

# 18.Exit

# &#x20;

# 

