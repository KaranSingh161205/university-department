# University Department Connection System

This is my Data Structures and Algorithms (DSA) console project written in C. It shows how different departments in a university are connected to each other using Graph concepts.

## Project & Student Details
- **Project Title:** University Department Connection System
- **Submitted By:** Karan Singh
- **Roll Number:** 25EACIT012
- **Serial / Group No.:** 66
- **Branch:** B.Tech Information Technology (IT)
- **College:** Arya College of Engineering (RTU)
- **Language Used:** C Language
- **DSA Concepts Covered:** Graph, Adjacency Matrix, BFS, DFS

## Idea of the Project
In a university campus, different buildings like Admin Block, CSE, IT, ECE, and Library are connected by roads or walkways. In this program:
- Each **Department** is a **Node (Vertex)**.
- Each **Pathway** between two departments is an **Edge**.

## DSA Concepts Used
1. **Graph (Undirected):** Since a road between two departments goes both ways, I used an undirected graph.
2. **Adjacency Matrix:** A 2D array `adj[20][20]` is used to store connections. `1` means connected and `0` means not connected.
3. **BFS (Breadth First Search):** Uses a simple array queue to visit nearby departments first (level by level).
4. **DFS (Depth First Search):** Uses recursion to go deep into one path before checking other paths.

## What the Program Can Do
- Show the list of all departments with their ID numbers.
- Add new departments (Note: use underscore `_` instead of spaces in names, like `Civil_Dept`).
- Connect any two departments together.
- Display the Adjacency Matrix.
- Perform BFS and DFS traversal from any department.
- Check if a path exists between two departments.

## How to Run the Code

1. Open terminal or command prompt in the project folder.
2. Compile the C file:
   ```bash
   gcc main.c -o project
