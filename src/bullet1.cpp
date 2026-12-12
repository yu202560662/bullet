#include<iostream>
#include<string>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;





// 主函数
int main()

{
Mat img,imgresize,imghsv,imgblur,mask,imgcanny,imggray;
int hmin=19,smin=54,vmin=112,hmax=136,smax=210,vmax=203;
namedWindow("TRACKBARS",(640,200));
createTrackbar("hmin","TRACKBARS",&hmin,179);
createTrackbar("smin","TRACKBARS",&smin,255);
createTrackbar("vmin","TRACKBARS",&vmin,255);
createTrackbar("hmax","TRACKBARS",&hmax,179);
createTrackbar("smax","TRACKBARS",&smax,255);
createTrackbar("vmax","TRACKBARS",&vmax,255);

// 定义图片路径
string path1="/home/yun/opencv_bullet/picture/1.jpg";
string path2="/home/yun/opencv_bullet/picture/2.jpg";
string path3="/home/yun/opencv_bullet/picture/3.jpg";
string path4="/home/yun/opencv_bullet/picture/4.jpg";
string path5="/home/yun/opencv_bullet/picture/5.jpg";

// 选择要检测的图片(path1,path2,path3....)
img=imread(path3);
resize(img,imgresize,Size(),0.5,0.5);
cvtColor(imgresize,imghsv,COLOR_BGR2HSV);
// // 缩小原图
// resize(img,imgresize,Size(),0.5,0.5);
// GaussianBlur(imgresize,imgblur,Size(5,5),0,0);
// Canny(imgblur,imgcanny,50,150);
// imshow("img",imgcanny);
// waitKey(0);

while (true)
{
 
Scalar lower(hmin,smin,vmin);
Scalar upper(hmax,smax,vmax);

inRange(imghsv,lower,upper,mask);
imshow("mask",mask);


waitKey(1);

}
return 0;
}