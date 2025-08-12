# USB Block Abstraction – CSE 330 Project 5

## 📌 Overview
This project implements a **Linux kernel module** that enables direct read/write access to a virtual USB storage device via the **block abstraction layer**.  
It supports both fixed-size and variable-size block operations at arbitrary offsets, allowing user programs to interact with the storage device at the block level.

Developed as part of **CSE 330: Operating Systems** at [Your University], this project demonstrates low-level kernel programming, block I/O handling, and device driver interaction.

---

## 🛠 Features
- **Direct block device access** from userspace via IOCTL calls
- Supports:
  - `READ` – Read from current offset
  - `WRITE` – Write to current offset
  - `READOFFSET` – Read from specified offset
  - `WRITEOFFSET` – Write to specified offset
- Handles variable block sizes (up to 512 bytes per BIO request)
- Persistent offset tracking between operations
- Implemented using Linux's **BIO** (Block I/O) API
- Tested with multiple read/write patterns and offsets

---

## 🧩 Tech Stack
- **Language:** C (Kernel Module)
- **Platform:** Linux Kernel 6.x
- **APIs:** BIO, blkdev_get_by_path, bio_alloc, bio_add_page, submit_bio_wait
- **Tools:** VirtualBox/VMware, Ubuntu VM with PostGIS

---

## 📂 Directory Structure
├── kmodule/ # Kernel module source code
├── outputs/ # Output screenshots for test cases
├── testcases/ # Provided test cases
├── test.sh # Test runner script
└── README.md # Project documentation


---

## 🚀 Setup & Usage

### Prerequisites
- Linux environment with kernel headers installed
- Virtual USB storage device (1GB) attached
- Git and Make installed

### Steps
1. Clone the repository:
   git clone https://github.com/YOUR_USERNAME/usb-block-abstraction.git
   cd usb-block-abstraction/kmodule
Build the kernel module:
make
Load the kernel module:
sudo insmod usb_block.ko
Run test cases:
cd ..
./test.sh read 512 10 0
Unload the module:
sudo rmmod usb_block
🧪 Test Cases
Project validated against all provided test cases, including:

Fixed-size and variable-size reads/writes

Large block sizes (up to 393,216 bytes)

Operations at high offsets (400+ MB)

