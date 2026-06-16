#include <iostream>
#include<opencv2/opencv.hpp>
using namespace cv;

int main(int, char**)
{
	Mat image = imread("cat.jpg");
	imshow("image", image);
	waitKey(0);
	double angle = 45;

	/*
	If the angle is positive, the image gets rotated in the counter-clockwise 
	direction. If you want to rotate the image clockwise by the same amount, 
	then the angle needs to be negative.

	Steps:

	1. First, get the center of rotation (image center).
	2. create 2D rotation matrix.
	3. Finally, apply affine transformation to image.

	Affine transformation is a geometric transformation used to modify the position, orientation, size, or shape of an image while preserving:

		Straight lines remain straight.
		Parallel lines remain parallel.
		Ratios of distances along the same line are preserved.

	*/


	// get the center coordinates of the image to create the 2D rotation matrix
	Point2f center((image.cols - 1) / 2.0, (image.rows - 1) / 2.0);

	// using getRotationMatrix2D() to get the rotation matrix
	Mat rotation_matix = getRotationMatrix2D(center, angle, 1.0);

	// we will save the resulting image in rotated_image matrix
	Mat rotated_image;
	// rotate the image using warpAffine
	warpAffine(image, rotated_image, rotation_matix, image.size());
	imshow("Rotated image", rotated_image);
	// wait indefinitely, press any key on keyboard to exit
	waitKey(0);
	// save the rotated image to disk
	imwrite("rotated_cat.jpg", rotated_image);

	return 0;
}