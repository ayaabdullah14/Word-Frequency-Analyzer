# Word Frequency Analyzer



A C program that reads a text file and performs word frequency analysis using a dual data structure approach — combining an AVL Tree for sorted storage with a Hash Table for fast lookups. Developed as a Data Structures course project at Birzeit University.

---
![Language](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Data Structures](https://img.shields.io/badge/Data%20Structures-AVL%20Tree%20%7C%20Hash%20Table-blueviolet?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complete-success?style=flat-square)
## Table of Contents

- [Overview](#overview)
- [Data Structures](#data-structures)
- [Features](#features)
- [Build & Run](#build--run)
- [How It Works](#how-it-works)

---

## Overview

The analyzer ingests a plain-text file, cleans the input by removing non-alphabetic characters, normalizes all words to uppercase, and then processes them through two data structures simultaneously. This dual approach allows both efficient frequency counting and sorted word output.

---

## Data Structures

| Structure | Role | Complexity |
|-----------|------|-----------|
| **AVL Tree** | Stores words in sorted, self-balanced order | O(log n) insert / search |
| **Hash Table** | Counts word frequency with fast lookup | O(1) average insert / search |

---

## Features

- **Text Normalization** — Strips punctuation and converts input to uppercase before processing
- **Word Insertion** — Simultaneously inserts into AVL Tree and Hash Table
- **Word Deletion** — Removes a word from both structures
- **Search** — Looks up any word and returns its frequency count
- **Top Frequency Report** — Displays the most frequently occurring words
- **Unique Word Count** — Reports the total number of distinct words found

---

## Build & Run

### Prerequisites

- GCC compiler
- A plain-text `.txt` input file

### Compile & Execute

```bash
# Compile
gcc P3_Word_Frequency_Analyzer.c -o analyzer -Wall

# Run with input file
./analyzer input.txt
```

---

## How It Works

```
Input File
    │
    ▼
Tokenization & Normalization
(remove punctuation, convert to UPPERCASE)
    │
    ├──────────────────────────────────┐
    ▼                                  ▼
AVL Tree                          Hash Table
(sorted storage)              (frequency counting)
    │                                  │
    └──────────────┬───────────────────┘
                   ▼
            Frequency Report
     (most common words, unique count)
```

---

> **Course:** Data Structures — Computer Engineering Department, Birzeit University
