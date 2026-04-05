# String Matching Algorithms: KMP & Aho-Corasick

## Introduction

This repository contains the C++ implementations and academic research documentation for two fundamental string-matching algorithms: **Knuth-Morris-Pratt (KMP)** and **Aho-Corasick**. 

String matching is a critical problem in computer science, heavily utilized in search engines, bioinformatics (DNA sequence analysis), and network intrusion detection systems. This project demonstrates the theoretical understanding and practical implementation of these algorithms, highlighting their efficiency in linear time complexities.

## Algorithms Overview

* **Knuth-Morris-Pratt (KMP):** An efficient string-searching algorithm optimized for finding a **single pattern** within a text. It utilizes a prefix array (LPS - Longest Proper Prefix which is also Suffix) to bypass redundant comparisons, achieving an $O(N + M)$ time complexity.
* **Aho-Corasick:** An advanced algorithm designed for **multiple pattern** matching simultaneously. By constructing a finite state machine (Automaton) resembling a Trie with fail links, it efficiently locates all occurrences of a dictionary of keywords within a text in linear time $O(N + M + Z)$ (where Z is the number of matches).

## Repository Structure

```text
String-Matching-Algorithms/
|-- docs/
|   |-- Report.pdf               # Comprehensive project report 
|   |-- Slide.pdf                # Presentation slides 
|-- src/
|   |-- aho_corasick.cpp         # C++ Implementation of Aho-Corasick Automaton
|   |-- kmp.cpp                  # C++ Implementation of KMP Algorithm
|-- README.md
```

## Setup and Execution

**Prerequisites:**
A standard C++ compiler (e.g., `g++`).

**Running KMP:**
```bash
cd src
g++ kmp.cpp -o kmp.exe
./kmp.exe
```

**Running Aho-Corasick:**
```bash
cd src
g++ aho_corasick.cpp -o aho_corasick.exe
./aho_corasick.exe
```
*(Follow the on-screen instructions in the terminal to input your text and patterns).*

## Authors

**Course:** Data Structures and Algorithms

K24 Honors Program - Faculty of Information Technology (FIT) - University of Science, VNU-HCM

**Team Members:**
* Phan Minh Anh - 24120498
* Vo Nhat Bao - 24120166
* Nguyen Le Thanh Huy - 24120501
