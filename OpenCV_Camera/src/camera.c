#include <opencv2/opencv.hpp> 
#include <stdio.h> 
#include <time.h> 
#include <windows.h>

using namespace cv; 

int main() 
{ 
    SetConsoleOutputCP(CP_UTF8);

    VideoCapture cap; 
    bool opened = false; 

    int backends[] = {CAP_DSHOW, CAP_MSMF, CAP_V4L2, CAP_ANY}; 
    const char* backend_names[] = {"CAP_DSHOW", "CAP_MSMF", "CAP_V4L2", "CAP_ANY"}; 

    for (int i = 0; i < 4; i++) { 
        cap.open(0, backends[i]); 
        if (cap.isOpened()) { 
            printf("使用 %s 后端打开摄像头成功！\n", backend_names[i]); 
            opened = true; 
            break; 
        } 
        printf("尝试 %s 后端失败\n", backend_names[i]); 
        cap.release(); 
    } 

    if (!opened) { 
        printf("无法打开摄像头！\n"); 
        printf("请检查：\n"); 
        printf("1. 摄像头是否已连接\n"); 
        printf("2. 摄像头是否被其他程序占用\n"); 
        printf("3. 是否安装了摄像头驱动\n"); 
        return -1; 
    } 

    cap.set(CAP_PROP_FRAME_WIDTH, 640); 
    cap.set(CAP_PROP_FRAME_HEIGHT, 480); 

    printf("摄像头已打开\n"); 
    printf("分辨率: %dx%d\n", (int)cap.get(CAP_PROP_FRAME_WIDTH), (int)cap.get(CAP_PROP_FRAME_HEIGHT)); 
    printf("帧率: %.1f\n", cap.get(CAP_PROP_FPS)); 
    printf("S:截图\n"); 
    printf("R:开始/停止录像\n"); 
    printf("ESC:退出\n"); 

    Mat frame; 

    VideoWriter writer; 

    bool recording = false; 

    int imgCount = 0; 
    int videoCount = 0; 

    while (1) 
    { 
        cap >> frame; 

        if (frame.empty()) { 
            printf("帧为空，退出...\n"); 
            break; 
        } 

        imshow("Camera", frame); 

        char key = waitKey(30); 

        if (key == 's' || key == 'S') 
        { 
            char filename[100]; 

            sprintf(filename, 
                    "images/screenshot_%d.jpg", 
                    imgCount++); 

            imwrite(filename, frame); 

            printf("截图保存：%s\n", filename); 
        } 

        if (key == 'r' || key == 'R') 
        { 
            if (!recording) 
            { 
                char videoname[100]; 

                sprintf(videoname, 
                        "videos/video_%d.avi", 
                        videoCount++); 

                writer.open( 
                    videoname, 
                    VideoWriter::fourcc('M','J','P','G'), 
                    20, 
                    Size(frame.cols, frame.rows)); 

                recording = true; 

                printf("开始录像：%s\n", videoname); 
            } 
            else 
            { 
                recording = false; 

                writer.release(); 

                printf("录像结束\n"); 
            } 
        } 

        if (recording) 
        { 
            writer.write(frame); 

            putText(frame, 
                    "REC", 
                    Point(20,50), 
                    FONT_HERSHEY_SIMPLEX, 
                    1, 
                    Scalar(0,0,255), 
                    2); 
        } 

        if (key == 27) 
            break; 
    } 

    cap.release(); 

    writer.release(); 

    destroyAllWindows(); 

    return 0; 
}