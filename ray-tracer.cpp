/// Include the image write library and enable it
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <filesystem>
#include <charconv>
#include <time.h>
#include "Vector3.hpp"
#include "Triangle.hpp"
#include "OBJ_parser.hpp"
#include "omp.h"

using namespace std;

/// Width of the final image
const int w = 640 * 4;

/// Height of the final image
const int h = 640 * 4;

/// The 1d array for storing the pixel we have generated
//set every area as default to background color to move singular computation 
//every time down below in the main loop???
unsigned char pixels[w * h * 3];

//for timing.
double start_time, end_time = 0; 

// //Left Wall
// Triangle triangle01 = Triangle{Vector3{-1, 1, -2}, Vector3{-1, 1, -1}, Vector3{-1, -1, -2}};
// Triangle triangle02 = Triangle{Vector3{-1, 1, -1}, Vector3{-1, -1, -1}, Vector3{-1, -1, -2}};

// //Right Wall
// Triangle triangle03 = Triangle{Vector3{1, 1, -1}, Vector3{1, 1, -2}, Vector3{1, -1, -2}};
// Triangle triangle04 = Triangle{Vector3{1, -1, -1}, Vector3{1, 1, -1}, Vector3{1, -1, -2}};

// //Top Wall
// Triangle triangle05 = Triangle{Vector3{-1, 1, -1}, Vector3{-1, 1, -2}, Vector3{1, 1, -2}};
// Triangle triangle06 = Triangle{Vector3{1, 1, -1}, Vector3{-1, 1, -1}, Vector3{1, 1, -2}};

// //Bottom Wall
// Triangle triangle07 = Triangle{Vector3{-1, -1, -2}, Vector3{-1, -1, -1}, Vector3{1, -1, -2}};
// Triangle triangle08 = Triangle{Vector3{-1, -1, -1}, Vector3{1, -1, -1}, Vector3{1, -1, -2}};

// //Back Wall
// Triangle triangle09 = Triangle{Vector3{-1, 1, -2}, Vector3{-1, -1, -2}, Vector3{1, -1, -2}};
// Triangle triangle10 = Triangle{Vector3{1, 1, -2}, Vector3{-1, 1, -2}, Vector3{1, -1, -2}};

// vector<Triangle> triangles = {
//     triangle01, triangle02,
//     triangle03, triangle04,
//     triangle05, triangle06,
//     triangle07, triangle08,
//     triangle09, triangle10}; 

string shapeName = "monkey"; //cin???

vector<Triangle> triangles = object_parser("OBJ\\" + shapeName + ".obj"); 
//vector or tuple of three arrays? which one is more preformant???
//x = [A.x B.x ... N.x] 
//y = [A.y B.y ... N.y]
//z = [A.z B.z ... N.z]
//are memory accesses slower or faster then struct member accessing???

//what to do with the texture (u, v) mapping??? (BVH)

//create BVH class: 8 points(four corners), and 2 children nodes (binary tree)
//keep as tree with pointers to children or turn to nomral array/vector???
  //faster to traverse pointers or a vector/array??
  //

//openmp or simd???
//for loop for(const Triangle &triangle: triangles) //for each triangle (assuming 1 object).
//for each triangle, has 3 points (9 floats), calculate 3 midpoints.
  //6 total values per triangle (simd?).
  //calculate centroid as primitive/simplification of shape.
    //(x1+x2+x3)/3, (y1+y2+y3)/3, (z1+z2+z3)/3, full formula in case of malformed triangles.
//int max_x, min_x, max_y, min_y, max_z, min_z;
//max_x, min_x, max_y, min_y, max_z, min_z = 0;
//int max_x = (fabs(new_max - max_x) > 0.000001) ? new_max: *do nothing*; 
//int min_x = (new_min <= min_x) ? new: ;
//..repeat 4 more times lmao.
//another function. or put it above with ternary operator?
//for loop that finds absolute x/-x, y/-y, z/-z. the naive bound that doesn't take into account 
//extreme spikyness/outliers (for the single object).

//another function, takes in vector of triangle centroids, refernece to parent empty bounding box.
  //tuple of triangle struct, centroid value(3 floats)?
//based off of parent bvh(aabb), seperate centroids into 2 children nodes/bounding boxes.
  //base the seperation on which center/centroid of bounding box?? 
  //recursive part of function or split into 2 functions?
  


//put background color here
Vector3 background_color = Vector3{255, 255, 255};

//void trace_ray_distance(const Vector3& origin, const Vector3& direction, float rt)
#pragma omp declare simd
float trace_ray_distance(const Vector3 &origin, const Vector3 &direction)
{
  float closest_t = INFINITY;

  for (const Triangle &triangle: triangles)
  {

    //Find where we hit the plane
    Vector3 edge_one = triangle.one - triangle.two;
    Vector3 edge_two = triangle.three - triangle.two;
    Vector3 p = edge_two.cross(edge_one);
    Vector3 abc = p.normalize();
    float d = -abc.dot(triangle.one);

    float t = -(abc.dot(origin) + d) / abc.dot(direction);

    if (t > closest_t || t <= 0) {
      continue;
    }

    Vector3 collision_point = (direction * t + origin);

    Vector3 minus_one = collision_point - triangle.one;
    Vector3 minus_two = collision_point - triangle.two;
    Vector3 minus_three = collision_point - triangle.three;

    float triangle_area = p.length() / 2;

    float area_one = minus_two.cross(minus_three).length() / 2;
    float area_two = minus_three.cross(minus_one).length() / 2;
    float area_three = minus_one.cross(minus_two).length() / 2;

    float u = area_one / triangle_area;
    float v = area_two / triangle_area;
    float a = area_three / triangle_area;

    float sum = u + v + a;

    float diff = abs(1 - sum);

    if (diff > 0.00001 || isnan(sum))
    {
      //I'm not in the triangle, continue?
      continue;
    }
    else
    {
      //in the triangle
      closest_t = t;
    }
  }
  //without this if the void return thingy works. 
  return closest_t;
}

//bounces had b = 2000, but program would not even run.
#pragma omp declare simd
//Vector3 trace_ray(Vector3 origin, Vector3 direction, int bounces = 1)
void trace_ray (const Vector3 &__restrict__ origin, const Vector3 &__restrict__ direction, Vector3 &__restrict__ rt_color, int max_bounces = 2) 
{
  //Vector3 color = Vector3{background_color.x, background_color.y, background_color.z};
  rt_color = Vector3{background_color.x, background_color.y, background_color.z};
  //std::cout << "inside trace ray after color is set." << endl;
  if(max_bounces <= 0) 
  {
    //return background_color;

    //return should exit function, this is like the base case LMAO.
    rt_color = background_color;
    return;
  }

  float closest_t = 1000000;
  //std::cout << "in trace_ray before for loop." << endl;
  for (const Triangle &triangle : triangles)
  {
    //Find where we hit the plane
    Vector3 edge_one = triangle.one - triangle.two;
    Vector3 edge_two = triangle.three - triangle.two;
    Vector3 p = edge_two.cross(edge_one);
    Vector3 abc = p.normalize();
    float d = -abc.dot(triangle.one);

    float t = -(abc.dot(origin) + d) / abc.dot(direction);

    if (t > closest_t || t <= 0) 
    {
      continue;
    }

    Vector3 collision_point = direction * t + origin;

    Vector3 minus_one = collision_point - triangle.one;
    Vector3 minus_two = collision_point - triangle.two;
    Vector3 minus_three = collision_point - triangle.three;

    float triangle_area = p.length() / 2;

    float area_one = minus_two.cross(minus_three).length() / 2;
    float area_two = minus_three.cross(minus_one).length() / 2;
    float area_three = minus_one.cross(minus_two).length() / 2;

    float u = area_one / triangle_area;
    float v = area_two / triangle_area;
    float a = area_three / triangle_area;

    float sum = u + v + a;

    float diff = abs(1 - sum);

    //smaller tolerance, the less speckling from self-intersection???
    if (diff > 0.00001 || isnan(sum))
    {
      // I'm not in the triangle, continue, skips to next triangle. 
      continue;
    }
    else
    {
      // I'm in the triangle
      closest_t = t;

      //this would be where the material would be called lol.
      Vector3 base_color = Vector3{255, 255, 255};

      //do we need the extra checking from .normalize() or could we just directly divide?
      Vector3 light_direction = Vector3{.5, 1, .5}.normalize();
      //Vector3 light_direction = Vector3{2, 1, .2};

      Vector3 ambient = base_color * .1;
      Vector3 normal = p.normalize();

      float strength = max(0.f, light_direction.dot(normal));

      Vector3 diffuse = base_color * strength;
      if(trace_ray_distance(collision_point, light_direction) != INFINITY)
      {
        diffuse = Vector3{0,0,0};
      }

      Vector3 reflective = Vector3{0, 0, 0};

      //what is up with this??
      //could be used for a material reflection check? like if it is relfective or not?
      //if(mat == reflective)??
      if(true)
      {
        Vector3 reflective_direction = direction - normal * 2 * normal.dot(direction);
        //reflective_direction *= 0.0001f; //to avoid the self-intersection bit, maybe solves speckling???
        //cout << reflective_direction << endl;

        //convert recursion to iterative? 
        //reflective = trace_ray(collision_point, reflective_direction, max_bounces - 1) //* .5;

        //nudge collision point a little furhter along reflective_direction to avoid self intersection??
        //test to see if this even does anything
        Vector3 col_p_offset = collision_point + (reflective_direction *= 0.00001); 

        //testing change, modifed is the new collision_point for now. 
        trace_ray(col_p_offset, reflective_direction, reflective, max_bounces - 1); 
        reflective *= .5;


        //what is changing? what values do we need in loop to get final color value?
        //what do diffuse ambinet need to be updated?
        // for(int i = 0; i < bounces; i++) 
        // {
        //   reflective = ... 
        //   at the end reflective * .5 (halved) (speed up float division?)
        //   if bounces intersects, add new color to intial color? or just the relfective bit??
        //   reflective = reflective + (new_reflective * .5f)???
        //   update collision_point (origin) and reflective_direction???
        //   
        //   else end loop
        //    
        // }
        diffuse *= .5;
        ambient *= .5;
      }

      Vector3 _color = ambient + diffuse + reflective;

      //color = _color;
      rt_color = _color;
     
    }
  }
  //not needed if the void thingy works. 
  //return color;
  //for the void style function.
  return;
}

vector<std::string> fast_to_str(vector<float> vals, int decimals) 
{
  vector<std::string> str_array = {};

  //should convert all float values.
  for(const float &v: vals) 
  {
    char buf[20];
    auto [ptr, ec] = to_chars(buf, buf + 20, v, std::chars_format::fixed, decimals);

    //make std::string
    std::string converted(buf, ptr);
    str_array.push_back(converted);

    //manually clear/zero out buffer.
    std::fill(std::begin(buf), std::end(buf), 0);
  }

  //returns vector of all four vectors. 
  return str_array;
}

//bulk trace-ray function for ease of re-use. 
//mode == 0, means send 1 test ray and populate the buffer like normal (initial low pass)
//if mode is 4, send 4 sub-pixels. 
//pass in cam_origin, color memory space and the ray(direction).
// void buffer_fill(int mode){
//   if(mode == 0){
//     //send one pixel at the center of the pixel. 
//     //load 3 pixels/6 unsigned chars at a time.
//     //usigned char r_test = abs(abs(r1 - r2) - abs(r1 - r3))
//     //usigned char g_test = abs(abs(g1 - g2) - abs(g1 - g3))
//     //usigned char b_test = abs(abs(b1 - b2) - abs(b1 - b3))
//     //(if r_test or g_test or b_test is different beyond a certaint amount)
//     //trace 
//     //if((r1 == r2 && r1 == r3) && (g1 == g2 && g1 == g3) && (b1 == b2 && b1 == b3))
//   } else if (mode == 4) {
//     //paste normal code here.
//   }
// }

//angle is angle in degrees, axis is a "x", "y", "z" or "n".
//rotation around the x/y/z axis or no rotation. 
void rotate_object(Vector3& origin, double angle, string axis) {
  Vector3 look_from = origin;
  Vector3 look_at = Vector3{0, 0, 0}; //test origin nest {0,0,0}
  Vector3 camera_up = Vector3{0, 1, 0};

  //
  Vector3 z_v, x_v, y_v;
  z_v, x_v, y_v = {0, 0, 0};

  //
  z_v = (look_at - look_from).normalize();
  y_v = camera_up;
  x_v = {z_v.x*y_v.x, z_v.y*y_v.y, z_v.z*y_v.z};
  
  //
  float rad = angle * (3.14159265 / 180.0);

  //x, x, x, y, y, y, z, z, z
  //should rotate around selected axis rad degrees?????
  vector<float> test = {x_v.x, x_v.y, x_v.z, y_v.x, y_v.y, y_v.z, z_v.x, z_v.y, z_v.z};
  vector<float> x_rotate = {1, 0, 0, 0, cos(rad), -sin(rad), 0, sin(rad), cos(rad)};
  vector<float> y_rotate = {cos(rad), 0, sin(rad), 0, 1, 0, -sin(rad), 0, cos(rad)};
  vector<float> z_rotate = {cos(rad), -sin(rad), 0, sin(rad), cos(rad), 0, 0, 0, 1};

  vector<float> rotate = {};

  //sets the rotation vector. 
  if(axis == "x")
  {
    rotate = x_rotate;
  } else if (axis == "y") {
    rotate = y_rotate;
  } else if (axis == "z") {
    rotate = z_rotate;
  } else if (axis == "n") {
    return; //no rotation.
  }
  
  //should rotate the vectors/verticies around chosen axis. 
  for (Triangle& tri: triangles) {
    tri.one.x = rotate[0]*tri.one.x + rotate[1]*tri.one.y + rotate[2]*tri.one.z;
    tri.one.y = rotate[3]*tri.one.x + rotate[4]*tri.one.y + rotate[5]*tri.one.z;
    tri.one.z = rotate[6]*tri.one.x + rotate[7]*tri.one.y + rotate[8]*tri.one.z;
    tri.two.x = rotate[0]*tri.two.x + rotate[1]*tri.two.y + rotate[2]*tri.two.z;
    tri.two.y = rotate[3]*tri.two.x + rotate[4]*tri.two.y + rotate[5]*tri.two.z;
    tri.two.z = rotate[6]*tri.two.x + rotate[7]*tri.two.y + rotate[8]*tri.two.z;
    tri.three.x = rotate[0]*tri.three.x + rotate[1]*tri.three.y + rotate[2]*tri.three.z;
    tri.three.y = rotate[3]*tri.three.x + rotate[4]*tri.three.y + rotate[5]*tri.three.z;
    tri.three.z = rotate[6]*tri.three.x + rotate[7]*tri.three.y + rotate[8]*tri.three.z;
  }
}

//intial multi-threading?
//1-> split work inside main into a # of threads.
//amd simd??? would need to re-write how vector3 functions work?
//would need to re-write with structure of arrays (arrays of x, y, z)
//each thread n could get a nth of the total work, would to break up array/work.
int main()
{
  //sub-folder name.
  filesystem::path subf = "ImageOutput";

  //
  if(!filesystem::exists(subf)) {
    filesystem::create_directories(subf);
  }

  start_time = omp_get_wtime();
  //cout << "start of main!" << endl;

  //normal set to one, increase z for larger objects.
  Vector3 cam_origin = Vector3{0, 0, 10};

  //
  double angle = 35.0;
  string axis_choice = "x";
  rotate_object(cam_origin, angle, axis_choice);

  //OpenMP enabled, sped up program execution by ~50%.
  #pragma omp parallel for simd collapse(2) 
  for (int y = 0; y < h; y++)
  {
    //While going down, loop over every pixel going right
    for (int x = 0; x < w; x++)
    {

      //cout << "how times the program runs." << endl;

      /// Figure out our index in the 1d array of pixels
      int index = y * w * 3 + x * 3;

      /// The value of the red channel (0-255)
      unsigned char r = background_color.x;

      /// The value of the green channel (0-255)
      unsigned char g = background_color.y;

      /// The value of the blue channel (0-255)
      unsigned char b = background_color.z;

      //cout << "this is before ray is computed" << endl;

      //offset values.
      //randomize offset values to get rid off noise patterns???
      float offset_25 = .0000025; //.0000025;
      float offset_75 = .0000075; //.0000075;

      //How raytrace?
      Vector3 target = Vector3{x/(float)w*2-1, -(y/(float)h*2-1), 0};
      Vector3 temp0 = (target - cam_origin);

      //normalization before or after adding the sub-pixel factor?
      Vector3 ray0 = temp0.normalize();
      Vector3 ray1 = temp0.normalize();
      Vector3 ray2 = temp0.normalize();
      Vector3 ray3 = temp0.normalize();
      //Vector3 ray4 = temp0.normalize();

      //color for pixel. 
      Vector3 color0_test = {0, 0, 0};
      Vector3 color1 = {0, 0, 0};
      Vector3 color2 = {0, 0, 0};
      Vector3 color3 = {0, 0, 0};
      //Vector3 color4 = {0, 0, 0};

      //test ray-trace, should hit the center of the pixel instead of the top-left corner. 
      ray0.x + 0.000025;
      ray0.y + 0.000025;
      trace_ray(cam_origin, ray0, color0_test);

      //naive implemntation where every pixel gets 4 rays.
      //i'm assuming id the whole images gets duped/fuzzy when then sub-pixel size is not small 
      //enough, so instead of a single pixel being blend, the whole macro-structure is jiggled.

      if(color0_test == background_color) {
        //if the color found is background skip the subpixel stuff.
        //should set color white, will be black if the rgb val is not set (remains 0 and is black).
        r = color0_test.x;
        g = color0_test.y;
        b = color0_test.z;
      } else {
        ray1.x += offset_75;
        ray1.y += offset_25;
        ray2.x += offset_25;
        ray2.y += offset_75;
        ray3.x += offset_75;
        ray3.y += offset_75;
        //ray4.x += offset_75;
        //ray4.y += offset_75;

        //temp for the camera testing from the raytracer in one weekend.
        trace_ray(cam_origin, ray1, color1);
        trace_ray(cam_origin, ray2, color2);
        trace_ray(cam_origin, ray3, color3);
        //trace_ray(cam_origin, ray4, color4);

        //average sub-pixel colors for the overall pixel.
        //average or pick the highest pixel value returned???
        Vector3 color_avg = color1 + color2 + color3 + color0_test; //color4;
        color_avg /= 4.0;

        r = color_avg.x;
        g = color_avg.y;
        b = color_avg.z;
      }

      //cout << "this is after ray has been traced." << endl;

      //intel de-noising bit goes here. 

      //Assign the r, g, and b values to the pixel at index.
      pixels[index] = r;
      pixels[index + 1] = g;
      pixels[index + 2] = b;
    }
  }
  
  //preformance time.
  end_time = omp_get_wtime();
  float spd = end_time - start_time; 
  cout << "Time elapsed: " << spd << endl;

  //what a pain.
  std::time_t t = std::time(nullptr);
  char buff[100];
  size_t test = std::strftime(buff, sizeof(buff), "%m-%d-%Y_%H-%M-%S%p_", std::localtime(&t));
  string date = buff;
  //cout << "buffer success?: " << test << endl;

  //for conversion function 
  vector<float> in0 = {spd};
  vector<float> in1 = {cam_origin.x, cam_origin.y, cam_origin.z};
  vector<float> in2 = {angle}; 

  //function calls for conversion.
  vector<string> out0 = fast_to_str(in0, 2);
  vector<string> out1 = fast_to_str(in1, 0);
  vector<string> out2 = fast_to_str(in2, 0);

  //timestamp_preformance(s)_x_y_z_shapeName.png
  filesystem::path name = date + out0.at(0) + "s" + "_" + out1.at(0) + "_" + out1.at(1) + "_" 
  + out1.at(2) + "_" + axis_choice + "_" + out2.at(0) + "_" + shapeName + ".png";
  //cout << name << endl;
  filesystem::path fullpath = subf / name;

  //Write the final image as a png.
  int result = stbi_write_png(fullpath.string().c_str(), w, h, 3, pixels, w * 3);


  //cout << "Did the image write?: " << result << endl;
  //cout << "timestamp: " + date << endl;
  return 0;
}
