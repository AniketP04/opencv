#include<opencv2/opencv.hpp>
#include<iostream>

using namespace std;
using namespace cv;

int main()
{
	// Read image
	Mat img = imread("cat.jpg");
	cout << "Width : " << img.size().width << endl;
	cout << "Height: " << img.size().height << endl;
	cout << "Channels: :" << img.channels() << endl;

	// Crop image 
	// cropped = img[start_row:end_row, start_col:end_col]
	Mat cropped_image = img(Range(80, 150), Range(150, 270));

	//display image
	imshow(" Original Image", img);
	imshow("Cropped Image", cropped_image);

	//Save the cropped Image
	imwrite("cropped_cat.jpg", cropped_image);

	return 0;
}
