#include <iostream>
#include <fstream>
#include <vector>
#include "file_util.h"
#include "matrix_SoA.hpp"

using namespace std;

tuple<Input_Matrix, Input_Matrix, Input_Matrix> object_parser(const string& file_name) {
    //intial SoA vertex "matrix" and finialized SoA matrix.
    Input_Matrix vert_matrix_init = {};
    Input_Matrix vert_matrix_fin = {};

    //initial SoA normal matrix and finalized matrix.
    Input_Matrix norm_matrix_init = {};
    Input_Matrix norm_matrix_fin = {};

    //initial SoA texture matrix and finalized matrix.
    Input_Matrix tex_matrix_init = {};
    Input_Matrix tex_matrix_fin = {};

    //contains the face indices, 9 indicies for 1 triangle.
    int face_idx[9] = {};

    //Vector that contains all the lines of the .obj file.
    vector<string> fileLines = readLines(file_name);

    //parsing through the fileLines vector contents, using split to get the parts of the line.
    for(int i = 0; i < fileLines.size(); i++) 
    {
        //string containing one line to be split upon. 
        string fileLine = fileLines.at(i);

        //calls split, which returns all the tokens from a line in a vector.
        char delim = ' ';
        vector<string> fileLineTokens = split(fileLine, delim);

        //grabs v/vt/vn/f lines. 
        string lineType = fileLineTokens.at(0); 

        //checks the type of the line and does some operation on it.
        if(lineType == "v") 
        {
            //adds one vertex worth of info to raw/inital struct.
            vert_matrix_init.x_x.push_back(stof(fileLineTokens.at(1)));
            vert_matrix_init.y_y.push_back(stof(fileLineTokens.at(2)));
            vert_matrix_init.z_z.push_back(stof(fileLineTokens.at(3)));

        } else if (lineType == "vn") 
        {
            //adds one vertex worth of info to raw/inital struct.
            norm_matrix_init.x_x.push_back(stof(fileLineTokens.at(1)));
            norm_matrix_init.y_y.push_back(stof(fileLineTokens.at(2)));
            norm_matrix_init.z_z.push_back(stof(fileLineTokens.at(3)));

        } else if (lineType == "vt") 
        {
            //adds one vertex worth of info to raw/inital struct.
            tex_matrix_init.x_x.push_back(stof(fileLineTokens.at(1)));
            tex_matrix_init.y_y.push_back(stof(fileLineTokens.at(2)));
            tex_matrix_init.z_z.push_back(0.0f);//???

        } else if (lineType == "f") 
        {
            //offset for saving indices.
            int offset = 0;

            //loop that finds 9 face indicies.
            for (int x = 1; x <= fileLineTokens.size() - 1; x++) 
            {
                //splits flt one of the face "x/x/x" values.
                vector<string> faceTokens = split(fileLineTokens.at(x), '/');

                //faceTokens = "x/x/x", grab all three x's and convert to integers.
                //minus one the values to get them zero indexed.
                for (int y = 0; y < faceTokens.size(); y++)
                {
                    //minus one to get zero indexed index.
                    face_idx[y + offset] = stoi(faceTokens.at(y)) - 1; 
                }   

                //offset.
                offset += 3;

            }
            //should run three times and add three verticies each time. 
            //3 values * 3 arrays -> first triangles worth of info should be in.
            //z is 3-value offset, 012,345,etc.
            //#pragma omp parallel for ????
            for (int z = 0; z < 9; z+=3) 
            {
                //grabs v/vn/vt lines from vertex_vec based of faceIdx, and respective vector.
                //adds one vertex worth of info to raw/inital struct.
                vert_matrix_fin.x_x.push_back(vert_matrix_init.x_x[face_idx[z]]);
                vert_matrix_fin.y_y.push_back(vert_matrix_init.y_y[face_idx[z+1]]);
                vert_matrix_fin.z_z.push_back(vert_matrix_init.z_z[face_idx[z+2]]);

                //grabs v/vn/vt lines from vertex_vec based of faceIdx, and respective vector.
                //adds one vertex worth of info to raw/inital struct.
                norm_matrix_fin.x_x.push_back(norm_matrix_init.x_x[face_idx[z]]);
                norm_matrix_fin.y_y.push_back(norm_matrix_init.y_y[face_idx[z+1]]);
                norm_matrix_fin.z_z.push_back(norm_matrix_init.z_z[face_idx[z+2]]);

                //grabs v/vn/vt lines from vertex_vec based of faceIdx, and respective vector.
                //adds one vertex worth of info to raw/inital struct.
                tex_matrix_fin.x_x.push_back(tex_matrix_init.x_x[face_idx[z]]);
                tex_matrix_fin.y_y.push_back(tex_matrix_init.y_y[face_idx[z+1]]);
                tex_matrix_fin.z_z.push_back(tex_matrix_init.z_z[face_idx[z+2]]);

            }

        } else 
        {
            //ignored line and continue to next iteration of loop.
            continue;
        }
    }

    //return SoA style matrix, return a tuple of arrays or just straight up return stuff.
    std::tuple<Input_Matrix, Input_Matrix, Input_Matrix> t0{vert_matrix_fin, norm_matrix_fin, tex_matrix_fin};
    return t0;
}