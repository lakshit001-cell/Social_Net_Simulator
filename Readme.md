# 🌐 Social Network Simulator

A command-line based social network simulator that allows users to create profiles, form friendships, analyze connections, and manage posts efficiently using graph algorithms and data structures.

---

## 🚀 Getting Started

### ▶️ Run the Program
- Run the provided **batch file** to compile and start the program  
- Follow the command syntax in the terminal  

---

## ⚠️ General Rules

- Commands must follow the exact syntax  
- Invalid commands will return an error  
- Operations involving non-existent users will return an error  

---

## 👥 User & Friendship Management

### ➕ ADD USER
```
ADD USER <USERNAME>
```
- Adds a new user to the network  

---

### 🤝 ADD FRIENDS
```
ADD FRIENDS <USER1> <USER2>
```
- Creates a friendship between two users  
- ❌ Error if either user does not exist  

---

### 📋 LIST FRIENDS
```
LIST FRIENDS <USER>
```
- Displays all friends of a user  
- Output is sorted **alphabetically**  

---

### 💡 SUGGEST FRIENDS
```
SUGGEST FRIENDS <USER> <N>
```
- Suggests friends based on **mutual friends (friends of friends)**  

Rules:
- Sorted by **number of mutual friends (descending)**  
- Ties broken **alphabetically**  
- If `N = 0` → no output  

---

## 🔗 Graph Analysis

### 🔍 DEGREES OF SEPARATION
```
DEGREES OF SEPARATION <USER1> <USER2>
```
- Computes the **shortest path** between two users  
- Uses **Breadth-First Search (BFS)**  

---

## 📝 Post Management

### 🆕 ADD POSTS
```
ADD POSTS <USER> "CONTENT"
```
- Adds a post for a user  
- Posts are stored using an **AVL Tree**  

---

### 📤 OUTPUT POSTS
```
OUTPUT POSTS <USER> <N>
```
- Displays posts in **reverse chronological order**  

Rules:
- If `N = -1` → display all posts  
- Otherwise → display latest `N` posts  

---

## 🧩 Features Overview

- Graph-based friendship network  
- BFS for shortest path computation  
- Friend recommendation system using mutual connections  
- Efficient post storage using **AVL Trees**  
- Alphabetical sorting and structured outputs  

---

## ⚡ Notes

- Ensure users exist before performing operations  
- Follow exact command formats to avoid errors  