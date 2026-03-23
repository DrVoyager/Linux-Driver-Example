# Linux Driver Development

A beginner-friendly Linux kernel module project with two examples.

## Prerequisites

```bash
sudo apt update
sudo apt install build-essential linux-headers-$(uname -r)
```

## Project Structure

```
.
├── hello_driver.c   # Simple hello world kernel module
├── simple_char.c    # Character device driver with read/write support
├── Makefile
└── README.md
```

---

## 1. Hello Driver

A minimal kernel module that prints a message when loaded and unloaded.

### Build & Run

```bash
make
sudo insmod hello_driver.ko
dmesg | tail          # should show: hello_driver: module loaded
sudo rmmod hello_driver
dmesg | tail          # should show: hello_driver: module unloaded
```

---

## 2. Simple Character Driver

A character device that stores data in a kernel buffer. Users can write to and read from it via `/dev/simple_char`.

### Build & Run

```bash
make
sudo insmod simple_char.ko
dmesg | tail          # note the major number printed, e.g. 240

sudo mknod /dev/simple_char c <major_number> 0
sudo chmod 666 /dev/simple_char
```

### Test

```bash
echo "hello kernel" > /dev/simple_char
cat /dev/simple_char
dmesg | tail
```

### Cleanup

```bash
sudo rmmod simple_char
sudo rm /dev/simple_char
```

---

## Useful Commands

```bash
lsmod | grep <module>   # list loaded modules
modinfo <module>.ko     # show module info
dmesg | tail            # kernel log
```

---

## Learning Path

1. Hello world kernel module
2. Character device driver
3. Read/write with kernel buffer  ← you are here
4. ioctl handling
5. Blocking I/O and wait queues
6. Interrupt handling
7. Bus-specific drivers (PCI, USB)
