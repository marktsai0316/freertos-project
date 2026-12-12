#include <stdio.h>
#include <pcap.h>

int main(void)
{
    pcap_if_t *devices;
    pcap_if_t *dev;
    char errbuf[PCAP_ERRBUF_SIZE];
    int index = 0;

    if (pcap_findalldevs(&devices, errbuf) == -1)
    {
        printf("Error: %s\n", errbuf);
        return 1;
    }

    for (dev = devices; dev != NULL; dev = dev->next)
    {
        printf("[%d] %s\n", ++index, dev->name);

        if (dev->description)
            printf("    %s\n", dev->description);
    }

    pcap_freealldevs(devices);

    return 0;
}