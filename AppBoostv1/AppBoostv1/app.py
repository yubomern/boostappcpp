from http import server
import sys 
import os 
import re 
import threading
import string
import asyncio 
import tkinter as  tk 
import socket

game_url ="https://avatarrgame.pythonanywhere.com/"


HOST  = '127.0.0.1' 
PORT  = 1822

class TcpServer :
    def __init__  (self,host=HOST,port=PORT) :
        self.host = host 
        self.port  = port
    
    def  connectapp (self) :
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s :
            s.bind((self.port , self.host)) 
            s.listen()
            conn,  addr  = s.accept()
            with conn :
                print(f"coonected  by {addr}")
                while True :
                    data  = conn.recv (1024)
                    if not data  :
                        break 
                    conn.sendall()




class TcpClient  :
    def   __init__(self,port =PORT  , host =HOST) :
        self.port  = port 
        self.host = host 
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s  :
            s.connect((self.host ,self.port))
            s.sendall(b" hello python from c++ ")
            data  = s.recv(1024) 
            print(f"data  recv is  <<  {data}")



if __name__ =='__main__':

    import time 
    server_app =TcpServer
    server_app.connectapp

    time.sleep(10)
    print(f"address port is  {PORT}" )
    client_app = TcpClient()
    