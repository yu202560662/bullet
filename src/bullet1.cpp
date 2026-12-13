#include<iostream>
#include<string>
#include<vector>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

// 定义参数结构体,给每张图片一份确定的合适的阀值,因为尝试过一套阀值很难做到5张图片的筛选
struct Parameter {
    string name;
    int hmin, smin, vmin;
    int hmax, smax, vmax;
    double area_min, area_max, circle_min;
    
};

static vector<Parameter> parameters = {
    {"1.jpg", 21, 39, 113,  32, 160, 219, 1500, 4500, 0.35},   
    {"2.jpg", 18, 36,  79,  32, 184, 255,  100, 3000, 0.20},
    {"3.jpg", 18, 35,  99,  33, 164, 255,  100, 3000, 0.45},
    {"4.jpg", 22, 36,  80,  48, 168, 245,  100, 3000, 0.55},
    {"5.jpg", 18, 32, 100,  52, 130, 220,   40, 2000, 0.30},
};





// 图片预处理
Mat process_imgages(const Mat&pictures,const Parameter& p)
{
Mat hsv,imgbur,mask;
cvtColor(pictures,hsv,COLOR_BGR2HSV);
GaussianBlur(hsv,imgbur,Size(5,5),0,0);
inRange(hsv, Scalar(p.hmin, p.smin, p.vmin),Scalar(p.hmax, p.smax, p.vmax), mask);
Mat kernel_e = getStructuringElement(MORPH_ELLIPSE, Size(7, 7));

erode(mask, mask, kernel_e);


return mask;

}

// 分水岭算法
Mat split_watershed(const Mat& mask, double ratio = 0.30)
{
   
    Mat dist;
    distanceTransform(mask, dist, DIST_L2, 5);
    normalize(dist, dist, 0, 1.0, NORM_MINMAX);     

    
    Mat sure_fg;
    threshold(dist, sure_fg, ratio, 1.0, THRESH_BINARY);
    sure_fg.convertTo(sure_fg, CV_8UC1, 255);

    
    Mat markers;
    connectedComponents(sure_fg, markers);  
    markers = markers + 1;                   
    markers.setTo(0, mask - sure_fg == 255); 

    
    Mat bgr;
    cvtColor(mask, bgr, COLOR_GRAY2BGR);     
    watershed(bgr, markers);

    return markers;
}

// 筛选轮轮廓
Mat filter_coutours(const Mat&mask,const Parameter&p,const Mat&input,int&n)
{   Mat out = input.clone();   
    
    Mat markers = split_watershed(mask, 0.30);   

    double maxLab;
    minMaxLoc(markers, nullptr, &maxLab);

    n = 0;
  for (int lab = 2; lab <= (int)maxLab; lab++) {
    Mat one = (markers == lab);          
    

    vector<vector<Point>> contours;
    findContours(one, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    double area=contourArea(contours[0]);
    if (area < p.area_min || area > p.area_max) continue;
    if (contours.empty()) continue;

    double per = arcLength(contours[0], true);             
    if (per <= 1) continue;
    if (4 * CV_PI * area / (per * per) < p.circle_min) continue;  

    drawContours(out, contours, 0, Scalar(0, 0, 255), 2);
    n++;
}
    return out;
}





// 主函数
int main()

{

int hmin=19,smin=54,vmin=112,hmax=136,smax=210,vmax=203;


// 定义图片路径
string path1="/home/yun/opencv_bullet/picture/1.jpg";
string path2="/home/yun/opencv_bullet/picture/2.jpg";
string path3="/home/yun/opencv_bullet/picture/3.jpg";
string path4="/home/yun/opencv_bullet/picture/4.jpg";
string path5="/home/yun/opencv_bullet/picture/5.jpg";

// 将图片转换成矩阵储存
Mat img1=imread(path1);
Mat img2=imread(path2);
Mat img3=imread(path3);
Mat img4=imread(path4);
Mat img5=imread(path5);

// 第一张图片和其他图片的像素尺寸不同要先统一
vector<Mat>pictures={img1,img2,img3,img4,img5};
Mat rotated,resized;
rotate(pictures[0],rotated,ROTATE_90_CLOCKWISE);
resize(rotated,resized,Size(1280,720),0,0,INTER_AREA);
pictures[0]=resized;


for (int i=0;i<pictures.size();i++)
{

    Mat mask = process_imgages(pictures[i], parameters[i]);
    int n =0;
    Mat out=filter_coutours(mask,parameters[i],pictures[i],n);

    cout << parameters[i].name << " 检出 " << n << " 个" << endl;
    imshow("img"+to_string(i+1),out);
    waitKey(0);
}



return 0;
}