@echo off

start ..\build\example.exe 10 recv.txt 127.0.0.2 127.0.0.1 11111
start ..\build\example.exe 10 send.txt 127.0.0.1 127.0.0.2 11111 task.txt
