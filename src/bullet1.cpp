#include<iostream>
#include<string>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;





// 主函数
int main()

{
Mat img,imgresize,imghsv,imgblur,mask;

// 定义图片路径
string path1="/home/yun/opencv_bullet/picture/1.jpg";
string path2="/home/yun/opencv_bullet/picture/2.jpg";
string path3="/home/yun/opencv_bullet/picture/3.jpg";
string path4="/home/yun/opencv_bullet/picture/4.jpg";
string path5="/home/yun/opencv_bullet/picture/5.jpg";

// 选择要检测的图片(path1,path2,path3....)
img=imread(path1);

// 缩小原图
resize(img,imgresize,Size(),0.3,0.3);
// if(img.empty()){ cout<<"读图失败: "<<path<<endl; return -1; }
// cvtColor(img,imghsv,COLOR_BGR2HSV);
// GaussianBlur(imghsv,imgblur,Size(3,3),0,0);
// namedWindow("TRACKBARS",(640,200));
// createTrackbar("hmin","TRACKBARS",&hmin,179);
// createTrackbar("smin","TRACKBARS",&smin,255);
// createTrackbar("vmin","TRACKBARS",&vmin,255);
// createTrackbar("hmax","TRACKBARS",&hmax,179);
// createTrackbar("smax","TRACKBARS",&smax,255);
// createTrackbar("vmax","TRACKBARS",&vmax,255);




// Scalar lower(hmin,smin,vmin);
// Scalar upper(hmax,smax,vmax);
// inRange(imgblur,lower,upper,mask);

// getContours(mask,img);
// imshow("img",img);
// imshow("mask",mask);

// for (int i=0;i<rois.size();i++)
// {   string st="ROI"+to_string(i);
//     imshow(st,rois[i]);
// }
imshow("img",imgresize);
waitKey(0);
return 0;
}