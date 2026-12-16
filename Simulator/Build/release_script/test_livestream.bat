@echo off
cd %1
echo > ..\test.lock
..\ffmpeg\bin\ffmpeg -y -v error -re -f lavfi -i color=c=black -f lavfi -i anullsrc -t 5 -c:v libx264 -preset veryfast -c:a aac -f flv %2 && echo SUCCESS || echo ERROR
del ..\test.lock
del %2
