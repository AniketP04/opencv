#include<opencv2/opencv.hpp>
#include<iostream>

// Namespace to nullify use of cv::function(); syntax
using namespace std;
using namespace cv;

int main()
{
	// Read the image using imread function
	Mat image = imread("cat.jpg");

	// Get height and width
	cout << "Original Height and Width :" << image.rows << "x" << image.cols << endl;



	/*
	Scaling Factor is usually a number that scales or multiplies some quantity.
	It helps keep the aspect ratio intact and preserves the display quality. 
	So the image does not appear distorted, while you are upscaling or downscaling it.
	*/

	// Scaling Up the image 1.2 times by specifying both scaling factors
	double scale_up_x = 1.2;
	double scale_up_y = 1.2;
	// Scaling Down the image 0.6 times specifying a single scale factor.
	double scale_down = 0.6;
	Mat scaled_f_up, scaled_f_down;
	//resize
	resize(image, scaled_f_down, Size(), scale_down, scale_down, INTER_LINEAR);
	imwrite("cat_scaledown.jpg", scaled_f_down);

	resize(image, scaled_f_up, Size(), scale_up_x, scale_up_y, INTER_LINEAR);
	imwrite("cat_sclaeup.jpg", scaled_f_up);


	// let's downscale the image using new  width and height
	int down_width = 300;
	int down_height = 200;
	// Create a matrix for redsized image
	Mat resized_down;

	//resize down
	resize(image, resized_down, Size(down_width, down_height), INTER_LINEAR);
	imwrite("cat_resize_down.jpg", resized_down);



	// let's upscale the image using new  width and height
	int up_width = 600;
	int up_height = 400;
	Mat resized_up;

	//resize up
	resize(image, resized_up, Size(up_width, up_height), INTER_LINEAR);
	imwrite("cat_resize_up.jpg", resized_up);

	return 0;
}