import threading
import time
import socket
import random

IP_HOST = "10.127.144.195"
PORT = 8058
PASSWORD = "openX....Khul jaA simsim...."

_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
_socket.connect((IP_HOST,PORT))
f = _socket.makefile("r", encoding="utf-8", newline="\n")

print("\x1B[94mconnected\x1B[0m\n")    #brightblue
def send(msg):
    _socket.sendall((msg + "\n").encode())

def receiver():
    for line in f: 
        print("Server:", line.strip())

threading.Thread(target=receiver, daemon=True).start()

time.sleep(0.5)
send(PASSWORD)
time.sleep(0.5)

bot_no = 1

LIST = [f"hii from bot{bot_no}",
            "hello", "nice to meet you", 
            "same",
            "hello client python here",
            "baka",
            "i am a idiot",
            "don't mess with me",
            "yank yank yank",
            "hey! there",
            "lalalalal lalalala la la \n la la ala 1st 2nd",
            "rise up",
            "WORRY NOT CITIZENS\nHOPE HAS ARRIVED!!!\nBECAUSE I AM HERE " 
            "ARISE!!!!!",
            "ELEVENTH FORM",
]
for i in range(5):
    index = random.randint(0,len(LIST)-1)
    send(LIST[index])
    time.sleep(1)

send("BYE")
_socket.close()
print("bot exited")

