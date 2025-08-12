#include <linux/kthread.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kallsyms.h>
#include <linux/skbuff.h>
#include <linux/freezer.h>
#include <linux/moduleparam.h>
#include <linux/mutex.h>

/* File IO-related headers */
#include <linux/fs.h>
#include <linux/bio.h>
#include <linux/buffer_head.h>
#include <linux/blkdev.h>
#include <linux/version.h>
#include <linux/blkpg.h>     
#include <linux/namei.h>     

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Adil Ahmad");
MODULE_DESCRIPTION("A Block Abstraction Read/Write for a USB device.");
MODULE_VERSION("1.0");

/* USB device name argument */
char* device = "/dev/sdb";
module_param(device, charp, S_IRUGO);


/* USB storage disk-related data structures */
unsigned int cur_dev_sec=0;
static struct block_device *bdevice = NULL;
static struct bio *usb_bio = NULL;
static struct file *usb_file = NULL;


bool kmod_ioctl_init(void);
void kmod_ioctl_teardown(void);

long rw_usb(char* data, unsigned int size, unsigned int offset, bool flag);

static bool open_usb(void)
{
    /* Open a file for the path of the usb */
usb_file=bdev_file_open_by_path(device, FMODE_READ | FMODE_WRITE, NULL, NULL);
if(IS_ERR(usb_file))
{
printk("error: failed to open device. (%s) \n", device);
usb_file=NULL;
return false;
}
bdevice=file_bdev(usb_file);
if(!bdevice || IS_ERR(bdevice)) 
{
printk("error: failed to get block device for (%s)\n", device);
fput(usb_file);
usb_file=NULL;
return false;
}
usb_bio=bio_alloc(bdevice,1,REQ_OP_WRITE, GFP_NOIO);
if(!usb_bio || IS_ERR(usb_bio))
{
printk("error: failed to allocate bio structure/\n");
fput(usb_file);
usb_file=NULL;
return false;
}
printk("success: opened %s as a block device\n", bdevice->bd_disk->disk_name);
return true;
}

long rw_usb(char* data, unsigned int size, unsigned int offset, bool flag)
{
unsigned int remaining = size;
unsigned int processed=0;
unsigned int sector_size=512;
unsigned int page_offset=0;
unsigned int chunk_size;

if(!data)
{
printk("error: null data pointer.\n");
return -1;
}

while(remaining>0)
{
chunk_size=(remaining>sector_size)?sector_size:remaining;
bio_set_dev(usb_bio,bdevice);
if(offset==-1)
{
usb_bio->bi_iter.bi_sector=cur_dev_sec;
}
else
{
usb_bio->bi_iter.bi_sector=offset/sector_size;
cur_dev_sec=usb_bio->bi_iter.bi_sector;
offset=-1;
}
if(flag)
usb_bio->bi_opf=REQ_OP_WRITE;
else
usb_bio->bi_opf=REQ_OP_READ;
if(bio_add_page(usb_bio, vmalloc_to_page(data), chunk_size, page_offset) <=0)
{
printk("error: bio_add_page failed.\n");
break;
}
int ret=submit_bio_wait(usb_bio);
if(ret<0)
{
printk("error: submit_bio_wait failed (%d)\n", ret);
break;
}
bio_reset(usb_bio, bdevice, FMODE_WRITE);

cur_dev_sec+=chunk_size/sector_size;
data+=chunk_size;
remaining-=chunk_size;
processed+=chunk_size;
page_offset+=chunk_size;
if(page_offset>=PAGE_SIZE)
{
page_offset=0;
}
cond_resched();
}
return processed;
}


static void close_usb(void)
{
    /* Close the file and device communication interface */
if(usb_bio && !IS_ERR(usb_bio))
{
bio_put(usb_bio);
usb_bio=NULL;
}
if(usb_file)
{
fput(usb_file);
usb_file=NULL;
}
}

static int __init kmod_init(void)
{
    pr_info("Hello World!\n");
    if (!open_usb()) {
        pr_err("Failed to open USB block device\n");
        return -ENODEV;
    }
    kmod_ioctl_init();
    return 0;
}

static void __exit kmod_fini(void)
{
    close_usb();
    kmod_ioctl_teardown();
    printk("Goodbye, World!\n");
}

module_init(kmod_init);
module_exit(kmod_fini);
