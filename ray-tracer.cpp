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
const int w = 640;

/// Height of the final image
const int h = 640;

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

//what to do with the texture (u, v) mapping??? 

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
      //rt = t;
    }
  }
  //without this if the void return thingy works. 
  return closest_t;
}

//moves hit check code for easier re-use to make a iterative tracer for the bounces.
// bool tri_hit(Triangle triangle){
//   bool hit_bool = false;

//   return hit_bool;
// }

//bounces had b = 2000, but program would not even run.
#pragma omp declare simd
//Vector3 trace_ray(Vector3 origin, Vector3 direction, int bounces = 1)
void trace_ray (const Vector3 &origin, const Vector3 &direction, Vector3 &rt_color, int max_bounces = 5) 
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

//intial multi-threading?
//1-> split work inside main into a # of threads?
////split input into n sub-tiles??? 680 x 680 -> 10 68 x 68 tiles
////would have to convert from inter-tile index to intra-tile main index for pixel assignment.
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

  Vector3 cam_origin = Vector3{0, 0, 10};
  //Vector3 camera_look_at = Vector3{0, 0, 0};
  //Vector3 camera_up = Vector3{0, 1, 0};

  //std::cout << "this is before looping starts" << endl;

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

      //super-sampling value.
      int super_n = 2;

      //How raytrace?
      Vector3 target = Vector3{x/(float)w*2-1, -(y/(float)h*2-1), 0};
      //Vector3 temp = (target - cam_origin);
      //Vector3 ray = temp.normalize();
      //// Vector3 temp0 = (target - cam_origin) += 0.00001;
      //// Vector3 temp1 = (target - cam_origin) -= 0.00001;
      Vector3 temp0 = (target - cam_origin);
      Vector3 temp1 = (target - cam_origin);
      Vector3 ray0 = temp0.normalize();
      Vector3 ray1 = temp1.normalize();

      //for loop n times, n=samples per pixel, divide by n for col_avg.
      //x_floor..s1..s2..x_ceiling.
      //Vector3 adjusted = {target.x - 0.00002, target.y + 0.00002, 0};
      //Vector3 color0, color1 = {0, 0, 0};
      //for(int i = 0; i < super_n; ++i)
      //{
      //
      //trace_ray(cam_origin, ray0 += {0.00001, ,0}, color)
      //only call second trace_ray if color is not the background color (stops super-sampling of pure white background)
      //trace_ray(cam_origin, ray1 -= {x+1-0.00001, ,0}, color)
      //
      //}

      //cout << "this is before ray is traced to figure out color." << endl;

      //color for pixel. 
      Vector3 color0, color1 = {0, 0, 0}; 
      trace_ray(cam_origin, ray0, color0); 
      trace_ray(cam_origin, ray1, color1);

      //average the values? or pick the highest value???
      Vector3 color_avg = (color0 + color1);
      //Vector3 col_avg_div = color_avg /= 2; <- if I go with the /= operator.
      Vector3 col_avg_div = {color_avg.x/2, color_avg.y/2, color_avg.z/2};

      //cout << "this is after ray has been traced." << endl;

      r = col_avg_div.x; //color.x;
      g = col_avg_div.y; //color.y;
      b = col_avg_div.z; //color.z;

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

  //function calls for conversion.
  vector<string> out0 = fast_to_str(in0, 2);
  vector<string> out1 = fast_to_str(in1, 0);

  //timestamp_preformance(s)_x_y_z_shapeName.png
  filesystem::path name = date + out0.at(0) + "s" + "_" + out1.at(0) + "_" + out1.at(1) + "_" 
  + out1.at(2) + "_" + shapeName + ".png";
  //cout << name << endl;
  filesystem::path fullpath = subf / name;

  //Write the final image as a png.
  int result = stbi_write_png(fullpath.string().c_str(), w, h, 3, pixels, w * 3);


  //cout << "Did the image write?: " << result << endl;
  //cout << "timestamp: " + date << endl;
  return 0;
}
