import socket
import sys

BMC_IP = sys.argv[1] if len(sys.argv) > 1 else "192.168.1.100"
SSDP_PORT = 1900

request = (
    "M-SEARCH * HTTP/1.1\r\n"
    f"HOST: {BMC_IP}:{SSDP_PORT}\r\n"
    'MAN: "ssdp:discover"\r\n'
    "MX: 3\r\n"
    "ST: urn:dmtf-org:service:redfish-rest:1\r\n"
    "\r\n"
)

with socket.socket(
    socket.AF_INET,
    socket.SOCK_DGRAM
) as sock:

    sock.settimeout(5)

    print(f"Send M-SEARCH to {BMC_IP}:{SSDP_PORT}")

    sock.sendto(
        request.encode("ascii"),
        (BMC_IP, SSDP_PORT)
    )

    try:
        data, address = sock.recvfrom(4096)

        print(f"\nResponse from {address}\n")
        print(data.decode("utf-8", errors="replace"))

    except socket.timeout:
        print("SSDP timeout")