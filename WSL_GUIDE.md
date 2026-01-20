# WSL Guide - Complete Explanation and Setup

## What is WSL?

**WSL (Windows Subsystem for Linux)** is a compatibility layer that allows you to run Linux directly on Windows without needing a virtual machine or dual-boot setup.

### Key Concepts:

1. **Not a Virtual Machine**: Unlike VirtualBox or VMware, WSL runs Linux natively on Windows using a lightweight translation layer. It's much faster and uses less resources.

2. **Full Linux Environment**: You get a real Linux terminal with access to:
   - Linux command-line tools (`gcc`, `make`, `bash`, etc.)
   - Linux system calls and APIs
   - Package managers (`apt`, `yum`, etc.)
   - All Linux development tools

3. **File System Access**:
   - **Windows → Linux**: Access Windows files from Linux at `/mnt/c/`, `/mnt/d/`, etc.
   - **Linux → Windows**: Your Linux files are stored in `\\wsl$\Ubuntu\home\yourusername\`

4. **Two Versions**:
   - **WSL 1**: Older, uses translation layer (slower)
   - **WSL 2**: Uses a real Linux kernel in a lightweight VM (faster, recommended)

## Your Current Setup

✅ **WSL 2 is installed**  
✅ **Ubuntu is installed and running**

## How to Use WSL

### Opening Ubuntu Terminal

**Option 1: From Windows Terminal/PowerShell**
```powershell
wsl
```
or
```powershell
ubuntu
```

**Option 2: From Start Menu**
- Search for "Ubuntu" in Start Menu
- Click on "Ubuntu" app

**Option 3: From File Explorer**
- Type `\\wsl$\Ubuntu` in address bar
- Right-click → "Open in Terminal"

### First Time Setup (if needed)

When you first launch Ubuntu, you'll be asked to:
1. Create a username (lowercase, no spaces)
2. Create a password (won't show characters as you type - this is normal!)

### Basic Linux Commands

```bash
# See where you are
pwd

# List files
ls
ls -la    # Detailed list

# Change directory
cd /mnt/c/Users/ninia/Repos/Kucharze

# See your home directory
cd ~
pwd    # Usually /home/yourusername

# Update package list
sudo apt update

# Install software
sudo apt install build-essential

# Exit WSL (or just close terminal)
exit
```

## Setting Up Your Development Environment

### Step 1: Install Build Tools

Open Ubuntu and run:
```bash
sudo apt update
sudo apt install build-essential
```

This installs:
- `gcc` (C compiler)
- `make` (build automation tool)
- `gdb` (debugger)
- Other essential development tools

### Step 2: Navigate to Your Project

Your Windows files are accessible at `/mnt/c/`:
```bash
cd /mnt/c/Users/ninia/Repos/Kucharze
ls
```

You should see:
- `main.c`
- `main.h`
- `Makefile`
- `README.md`

### Step 3: Compile Your Program

```bash
make
```

This will create an executable called `kucharze`.

### Step 4: Run Your Program

```bash
./kucharze
```

Press `Ctrl+C` to stop it.

## Working with Files

### Editing Files

**Option 1: Use Windows editors**
- Edit files in VS Code, Notepad++, etc. on Windows
- Changes are immediately visible in WSL
- **Recommended**: Install VS Code with "WSL" extension for best experience

**Option 2: Use Linux editors**
```bash
nano main.c      # Simple text editor
vim main.c       # Advanced editor (steep learning curve)
```

### File Permissions

Linux has file permissions. If you get "Permission denied":
```bash
chmod +x kucharze    # Make executable
```

## VS Code Integration (Recommended)

1. **Install VS Code** (if not already installed)
2. **Install "WSL" extension** in VS Code
3. **Open folder in WSL**:
   - Press `F1`
   - Type "WSL: Connect to WSL"
   - Navigate to your project folder

Now you can:
- Edit files in VS Code
- Use integrated terminal (runs in WSL)
- Debug Linux programs
- Use IntelliSense for Linux APIs

## Common WSL Commands

```powershell
# From Windows PowerShell/CMD:

wsl                    # Start default Linux distro
wsl -d Ubuntu          # Start specific distro
wsl --list             # List installed distros
wsl --list --verbose   # Detailed list with status
wsl --shutdown         # Shutdown all WSL instances
wsl --terminate Ubuntu # Stop specific distro

# From inside WSL (Linux):

exit                   # Exit WSL
pwd                    # Print working directory
cd /mnt/c/...          # Access Windows C: drive
```

## Advantages of WSL

✅ **Fast**: Much faster than VMs  
✅ **Integrated**: Works seamlessly with Windows  
✅ **Lightweight**: Uses minimal resources  
✅ **Real Linux**: Full Linux kernel (WSL 2)  
✅ **Easy Setup**: One command to install  
✅ **File Access**: Easy access to Windows files  

## Troubleshooting

### "Command not found"
Install the package:
```bash
sudo apt update
sudo apt install <package-name>
```

### "Permission denied"
```bash
chmod +x filename    # Make executable
sudo <command>       # Run as administrator
```

### "Cannot access Windows files"
Make sure you're using `/mnt/c/` path:
```bash
cd /mnt/c/Users/ninia/Repos/Kucharze
```

### WSL won't start
```powershell
wsl --shutdown
wsl
```

### Need to reset Ubuntu
```powershell
wsl --unregister Ubuntu
wsl --install Ubuntu
```

## Next Steps

1. ✅ WSL is installed
2. ✅ Ubuntu is installed
3. ⏭️ Install build tools: `sudo apt update && sudo apt install build-essential`
4. ⏭️ Navigate to project: `cd /mnt/c/Users/ninia/Repos/Kucharze`
5. ⏭️ Compile: `make`
6. ⏭️ Run: `./kucharze`

## Quick Reference

| Task | Command |
|------|---------|
| Open WSL | `wsl` or `ubuntu` |
| Update packages | `sudo apt update` |
| Install software | `sudo apt install <name>` |
| Go to Windows C: | `cd /mnt/c` |
| Go to home | `cd ~` |
| Compile | `make` |
| Run program | `./kucharze` |
| Exit WSL | `exit` |
