# io_proxy
Linux kernel module that acts as a proxy for inb/outb execution in Lockdown mode

# Compiling
Since this module is built against the Linux kernel, it requires the appropriate headers for the current kernel. This also means that it will need to be recompiled if the kernel is updated. Below is a list of steps for compiling and installing this module for the current kernel.

## Dependencies
The commands to install the dependencies varies between distros. Below are instructions for some common distros.
<details open>
<summary><h5>Debian / Ubuntu</h5></summary>

* `sudo apt update`
* `sudo apt install git build-essential linux-headers-$(uname -r)`
</details>

<details open>
<summary><h5>Fedora</h5></summary>

* `sudo dnf install git kernel-devel`
</details>

<details open>
<summary><h5>CentOS</h5></summary>

* `sudo yum install git gcc "kernel-devel-uname-r = $(uname -r)"`
</details>

After the dependencies are installed the source files can be downloaded and compiled.
* `git clone https://github.com/ruggedscience/io_proxy.git`
* `make`

If everything goes well the module should be built and there should be an ***io_proxy.ko*** file in the current directory. The module can be loaded in the current state using `sudo insmod io_proxy.ko`. To verify the module successfully loaded run `lsmod | grep io_proxy` and see if it is listed. To remove the module run `sudo rmmod io_proxy`. This approach is good for testing but not ideal for long term use as the module can't be automatically loaded during boot.

# Installation
To install the module into the default system module location run `sudo make install`. There may be some errors about SSL but this is normal.  
*For more information about signing the module see the [Kernel Docs](https://www.kernel.org/doc/html/v4.15/admin-guide/module-signing.html).*

Once the module has been installed it can be loaded using `sudo modprobe io_proxy`. Again, this is temporary and won't persist between boots. To make it permenant run `sudo echo "io_proxy" >> /etc/modules-load.d/io_proxy.conf` or manually add `io_proxy` to the `/etc/modules` file.
