#include<iostream>
#include<string>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;





// 主函数
int main()

{
Mat img,imgresize,imghsv,imgblur,mask,imgcanny;

// 定义图片路径
string path1="/home/yun/opencv_bullet/picture/1.jpg";
string path2="/home/yun/opencv_bullet/picture/2.jpg";
string path3="/home/yun/opencv_bullet/picture/3.jpg";
string path4="/home/yun/opencv_bullet/picture/4.jpg";
string path5="/home/yun/opencv_bullet/picture/5.jpg";

// 选择要检测的图片(path1,path2,path3....)
img=imread(path1);

// 缩小原图
resize(img,imgresize,Size(),0.5,0.5);
GaussianBlur(imgresize,imgblur,Size(5,5),0,0);
Canny(imgblur,imgcanny,50,150);
imshow("img",imgcanny);
waitKey(0);
return 0;
}