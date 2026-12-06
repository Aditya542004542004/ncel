// Assignment 17: Packet Header Parser (Ethernet, IP, TCP, UDP) using a RAW socket
// Linux only, needs root:  g++ 17_packet_parser.cpp -o sniff && sudo ./sniff
// Layers are nested:  [Ethernet][IP][TCP or UDP][data]
// We just move a pointer past each header and cast it to the matching struct.
#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <linux/if_ether.h>     // ethhdr
#include <netinet/ip.h>         // iphdr
#include <netinet/tcp.h>        // tcphdr
#include <netinet/udp.h>        // udphdr
using namespace std;

void printMac(const char* label, unsigned char* m) {
    printf("%s%02x:%02x:%02x:%02x:%02x:%02x\n", label, m[0], m[1], m[2], m[3], m[4], m[5]);
}

int main() {
    // Capture every Ethernet frame (ETH_P_ALL)
    int sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sock < 0) { cout << "Run with sudo\n"; return 1; }

    unsigned char buf[65536];
    for (int count = 1; count <= 10; ) {                 // capture 10 IP packets
        int n = recv(sock, buf, sizeof(buf), 0);
        if (n <= 0) continue;

        // ---- Layer 2: Ethernet ----
        ethhdr* eth = (ethhdr*)buf;
        if (ntohs(eth->h_proto) != ETH_P_IP) continue;   // only look at IPv4
        cout << "\n===== Packet " << count++ << " (" << n << " bytes) =====\n";
        printMac("Src MAC: ", eth->h_source);
        printMac("Dst MAC: ", eth->h_dest);

        // ---- Layer 3: IP (starts right after the 14-byte Ethernet header) ----
        iphdr* ip = (iphdr*)(buf + sizeof(ethhdr));
        cout << "Src IP : " << inet_ntoa(*(in_addr*)&ip->saddr) << endl;
        cout << "Dst IP : " << inet_ntoa(*(in_addr*)&ip->daddr) << endl;
        cout << "TTL    : " << (int)ip->ttl << "  Protocol: " << (int)ip->protocol << endl;

        // IP header length is in 4-byte words (ihl)
        unsigned char* next = buf + sizeof(ethhdr) + ip->ihl * 4;

        // ---- Layer 4: TCP (6) or UDP (17) ----
        if (ip->protocol == IPPROTO_TCP) {
            tcphdr* tcp = (tcphdr*)next;
            cout << "TCP  src port: " << ntohs(tcp->source)
                 << "  dst port: " << ntohs(tcp->dest)
                 << "  seq: " << ntohl(tcp->seq) << endl;
        } else if (ip->protocol == IPPROTO_UDP) {
            udphdr* udp = (udphdr*)next;
            cout << "UDP  src port: " << ntohs(udp->source)
                 << "  dst port: " << ntohs(udp->dest)
                 << "  length: " << ntohs(udp->len) << endl;
        } else cout << "Other protocol\n";
    }
    close(sock);
    return 0;
}
