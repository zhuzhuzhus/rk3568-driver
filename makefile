KDIR := /root/macos/3568/atomipisdk/kernel
OUTDIR := $(PWD)/modules_out

SUBDIRS := test dsi smp

.PHONY: all clean tmp

EXTRA_CFLAGS="-w"

all:
	@mkdir -p $(OUTDIR)
	@for dir in $(SUBDIRS); do \
		$(MAKE) -C $(KDIR) M=$(PWD)/$$dir modules; \
		cp $$dir/*.ko $(OUTDIR)/; \
	done
	make tmp

clean:
	@for dir in $(SUBDIRS); do \
		$(MAKE) -C $(KDIR) M=$(PWD)/$$dir clean; \
	done
	rm -rf $(OUTDIR)/*.ko

tmp:
	@for dir in $(SUBDIRS); do \
	    find $$dir -type f \( -name "*.o" -o -name "*.mod.*" -o -name "*.mod" -o -name "*.cmd" -o -name "*.order" -o -name "Module.symvers" -o -name "*.symvers" -o -name "*.mod.c" \) -exec rm -f {} +; \
	done
	@echo "currdir = $(shell pwd)"
