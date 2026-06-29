obj-m += my_driver.o

all:
	make -C /home/adity/WSL2-Linux-Kernel M=$(PWD) modules

clean:
	make -C /home/adity/WSL2-Linux-Kernel M=$(PWD) clean