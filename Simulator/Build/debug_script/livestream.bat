echo > ..\record.lock
start ..\ffmpeg\bin\ffplay -i udp://127.0.0.1:1234 -window_title %1 -fflags nobuffer -flags low_delay -f mpegts -vf scale=iw:ih
..\ffmpeg\bin\ffmpeg -y -re -i dummy_video.mp4 ^
-filter_complex "[v]split=2[out1][out2]" ^
-map "[out1]" -map 0:a -c:v libx264 -preset veryfast -c:a copy -f flv %2 ^
-map "[out2]" -preset veryfast -f mpegts -omit_video_pes_length 1 udp://127.0.0.1:1234
del ..\record.lock
del %2
