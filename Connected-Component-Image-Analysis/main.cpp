#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/core/utility.hpp>
#include <opencv2/highgui.hpp>

using namespace cv;
using namespace std;

/*
			Input Image
				|
				|
				v
			Noise Removal
				|
				|
				v
	Light Correction / Background Removal
				|
				|
				v
			Thresholding
				|
				|
				v
	Connected Components / Contour Segmentation
*/

const char* keys =
{
	// {name aliases | default_value | desc }

	"{help h usgae ? | | print this message}"
	"{@image || Image to process}"
	"{@lightPattern || Image light pattern to apply to image input}"
	"{lightMethod | 1 | Method to remove background light, 0 difference, 1 div, 2 no light removal }"
	"{segMethod | 1 | Method to segment: 1 connected Components, 2 connected components with stats}"
};

/*
Remove the light and return new image without light

@param img Mat image to remove the light pattern
@param pattern Mat image with lightt pattern
@returnn a new image Mat without light
*/

Mat removeLight(Mat img, Mat pattern, int method)
{
	Mat aux;

	// if method is normalization
	if (method == 1)
	{
		Mat img32, pattern32;
		img.convertTo(img32, CV_32F);
		pattern.convertTo(pattern32, CV_32F);

		// Divide the image by the pattern
		aux = 1 - (img32 / pattern32);

		// Convert 8 bits format
		aux.convertTo(aux, CV_8U, 255);
	}
	else {
		aux = pattern - img;
	}

	return aux;
}

/*
Calculate image pattern from an input image

@param img Mat inpute image to calculate the light pattern
@return a Mat pattern image
*/

Mat calculateLightPattern(Mat img)
{
	Mat pattern;

	blur(img, pattern, Size(img.cols / 3, img.cols / 3));
	return pattern;
}

// Generate a random BGR color
static Scalar randomColor(RNG& rng)
{
	// Generate a random 32-bit unsigned integer
	auto icolor = (unsigned) rng;

	return Scalar(
		icolor & 255,					// Blue Channel (lowest 8 bits)
		(icolor >> 8) & 255,			// Green Channel (next 8 bits)
		(icolor >> 16) & 255			// Red Channel (next 8 bits)
	);
}

void ConnectedComponents(Mat img)
{

	// Use connected components to divide out possibles parts of images
	Mat labels;
	auto num_objects = connectedComponents(img, labels);

	// Check the number of objects detected
	if (num_objects < 2)
	{
		cout << "No objects detected" << endl;
		return;
	}
	else {
		cout << "No. of objects detected: " << num_objects - 1 << endl;
	}

	// Create output image coloring the objects
	Mat output = Mat::zeros(img.rows, img.cols, CV_8UC3);
	RNG rng(0xFFFFFFFF);

	for (auto i = 1; i < num_objects; i++) {
		Mat mask = labels == i;
		output.setTo(randomColor(rng), mask);
	}

	imshow("Connected Components", output);
	imwrite("connected_components.png", output);

	waitKey(0);
	destroyAllWindows();
}

void ConnectedComponentsStats(Mat img)
{
	Mat labels, stats, centroids;
	auto numb_objects = connectedComponentsWithStats(img, labels, stats, centroids);

	// Check the number of objects detected
	if(numb_objects < 2){
		cout << "no objevts" << endl;
		return;
	}
	else {
		cout << "No. of objects detected: " << numb_objects - 1 << endl;
	}

	// Create output image coloring the objects and show area
	Mat output = Mat::zeros(img.rows, img.cols, CV_8UC3);
	RNG rng(0xFFFFFFFF);

	// For clear visibility num_objects is 6
	for (auto i = 1; i < 10; i++) {

		double cx = centroids.at<double>(i, 0);
		double cy = centroids.at<double>(i, 1);

		cout << "object" << i << "with pos:" << cx << "," << cy << ")" << "with area" << stats.at<int>(i, CC_STAT_AREA) << endl;
		Mat mask = labels == i;
		output.setTo(randomColor(rng), mask);

		// draw text with area
		stringstream ss;
		ss << "area: " << stats.at<int>(i, CC_STAT_AREA);

		Point center((int)cx, (int)cy);

		putText(output,
			ss.str(),
			center,
			FONT_HERSHEY_SIMPLEX,
			0.8,
			Scalar(255, 255, 255),
			2,
			LINE_AA);
	}

	imshow("Connected Components Stats", output);
	imwrite("connected_components_stats.png", output);

	waitKey(0);
	destroyAllWindows();

}


int main(int argc, const char** argv)
{
	CommandLineParser parser(argc, argv, keys);
	parser.about("Preprocessing and Segmentation");

	if (parser.has("help"))
	{
		parser.printMessage();
		return 0;
	}

	String img_file = parser.get<String>(0);
	String light_pattern_file = parser.get<String>(1);
	auto method_light = parser.get<int>("lightMethod");
	auto method_seg = parser.get<int>("segMethod");
	
	if (!parser.check())
	{
		parser.printErrors();
		return 0;
	}

	// Load image to process
	Mat img = imread(img_file, 0);
	if (img.data == NULL){
		cout << "Error loading image " << img_file << endl;
		return 0;
	}

	// Remove noise
	Mat img_noise, img_box_smooth;
	medianBlur(img, img_noise, 3);
	blur(img, img_box_smooth, Size(3, 3));

	// Load image to process
	Mat light_pattern = imread(light_pattern_file, 0);
	if (light_pattern.data == NULL) {

		// Calculate light pattern
		light_pattern = calculateLightPattern(img_noise);
	}
	medianBlur(light_pattern, light_pattern, 3);

	// Applying light pattern
	Mat img_no_light;
	img_noise.copyTo(img_no_light);
	if (method_light != 2) {
		img_no_light = removeLight(img_noise, light_pattern, method_light);
	}

	//Binarize image for segmentation
	Mat img_thr;
	if (method_light != 2) {
		threshold(img_no_light, img_thr, 30, 255, THRESH_BINARY);
	}
	else {
		threshold(img_no_light, img_thr, 125, 255, THRESH_BINARY_INV);
	}

	imshow("Threshold", img_thr);
	imwrite("threshold.png", img_thr);

	switch (method_seg) {
		case 1:
			ConnectedComponents(img_thr);
			break;
		case 2:
			ConnectedComponentsStats(img_thr);
			break;
	}

	Mat row1, row2, final_display;

	hconcat(img, img_noise, row1);
	hconcat(light_pattern, img_no_light, row2);

	vconcat(row1, row2, final_display);

	imshow("Pipeline Stages", final_display);
	imwrite("pipeline_stages.png", final_display);

	waitKey(0);
	destroyAllWindows();

}
