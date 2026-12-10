//Imports are here
#include <iostream>
#include <fstream>
#include <vector>
#include "file_util.h"
#include "Vector3.hpp"
#include "Triangle.hpp"

using namespace std;

//main function, probably contain args for the parser, should it be a function instead???
//If I turn it into a function, make it return a vector of triangles lmao.
vector<Triangle> object_parser(const string& file_name)
{   
    //string of filename to parse. replace this later. or have it be user input?
    //string file_name = "test_obj.obj";

    //Vector that contains all the lines of the .obj file.
    vector<string> fileLines = readLines(file_name);

    //print testing.
    // cout << "There are " << fileLines.size() << " elements in the vector." << endl;

    //4 vectors, 3 vectors of vector3's, final vector of triangles.
    vector<Vector3> vertex_vec = {};
    vector<Vector3> vnorm_vec = {};

    //contains the texture values.
    vector<Vector3> vtext_vec = {};

    //contains all the vertexs and normals.
    //vector<Vector3> raw_vec = {};

    //will contain constructed triangles to be returned.
    vector<Triangle> triangle_vec = {};
    int faceIdx[9] = {};

    //parsing through the fileLines vector contents, using split to get the parts of the line.
    for(int i = 0; i < fileLines.size(); i++)
    {
        //string containing one line to be split upon. 
        string fileLine = fileLines.at(i);

        //print testing.
        //cout << "##########" << "One whole line: " << fileLine << endl;

        //calls split, which returns all the tokens from a line in a vector.
        char delim = ' ';
        vector<string> fileLineTokens = split(fileLine, delim);

        //print testing.
        // cout << "Tokens from one line: ";
        // for (string t: fileLineTokens)
        // {
        //     cout << t << " ";
        // }
        // cout << endl;
        
        //ignores non f/v/vt/vn lines. 
        string lineType = fileLineTokens.at(0); 

        //print test.
        //cout << "line type: " << lineType << endl;

        //ignores 'junk' values, saves valid lines to their respective vector buffers.
        if(lineType == "v") 
        {   
            //saves vertex info as a Vector3 to be saved in another vector_vec buffer.
            Vector3 vertex = {stof(fileLineTokens.at(1)), 
                              stof(fileLineTokens.at(2)), 
                              stof(fileLineTokens.at(3))};
            

            //print testing.
            //cout << "Vertex:" << vertex << endl;
            
            //saves vertex to vertex_vec vector. 
            vertex_vec.push_back(vertex);

            //would not be needed when switching to SoA style.
            //raw_vec.push_back(vertex);

            //for cleaner output.
            //cout << "##########" << endl;
            
        } else if(lineType == "vn") 
        {
            //save normal info in vector3 
            Vector3 normal = {stof(fileLineTokens.at(1)), 
                              stof(fileLineTokens.at(2)), 
                              stof(fileLineTokens.at(3))};


            //print testing.
            //cout << "Normal:" << normal << endl;

            //saves normal to vnorm_vec buffer.
            vnorm_vec.push_back(normal);

            //would not be needed when switching to SoA style.
            //raw_vec.push_back(normal);

            //for cleaner output.
            //cout << "##########" << endl;

            // //ignore the vt u, v texture coords for now lmao
            // continue;

        } else if(lineType == "vt") 
        {
            //constructs vector3 of texture.
            Vector3 texture = {stof(fileLineTokens.at(1)), 
                                 stof(fileLineTokens.at(2)), 
                                 0.0f};

            //print testing.
            //cout << "texture:" << texture << endl;

            //adds texture to vtext_vec.
            vtext_vec.push_back(texture);

            //adds vt to raw_vec vector.
            //would not be needed when switching to SoA style.
            //raw_vec.push_back(texture); 

            //for cleaner output.
            //cout << "##########" << endl;

        } else if(lineType == "f") 
        {
            //offset for saving indices.
            int offset = 0;
            
            //vector<string> faceTokens0 = split(fileLineTokens.at(1), '/');
            //vector<string> faceTokens1 = split(fileLineTokens.at(2), '/');
            //vector<string> faceTokens2 = split(fileLineTokens.at(3), '/');

            //faceIdx[0] = stoi(faceTokens0[0]) - 1;\
            //1
            //2
            //3
            //4
            //5
            //6
            //7
            //8
            //9

            //Triangle temp_tri = Triangle{Vector3{raw_vec.at(faceIdx[z])},
            //                             Vector3{raw_vec.at(faceIdx[z + 1])}, 
            //                             Vector3{raw_vec.at(faceIdx[z + 2])}};


            // -> v/vt/vn
            //"f x/x/x x/x/x x/x/x" -> "x/x/x" "x/x/x" "x/x/x"
            //fileLineTokens should have length 4, adjust parameters to get right indexing.
            for (int x = 1; x <= fileLineTokens.size() - 1; x++) 
            {
                //splits flt one of the face "x/x/x" values.
                vector<string> faceTokens = split(fileLineTokens.at(x), '/');

                // //print testing.
                // cout << "Face tokens: ";
                // for (string ft: faceTokens) 
                // {
                //     cout << ft << " ";
                // }
                // cout << endl;

                //faceTokens = "x/x/x", grab all three x's and convert to integers.
                //minus one the values to get them zero indexed.
                for (int y = 0; y < faceTokens.size(); y++)
                {
                    //minus one to get zero indexed index.
                    faceIdx[y + offset] = stoi(faceTokens.at(y)) - 1; 
                }   

                //offset.
                offset += 3;
                //cout << "Current face_idx elements:" << offset << endl;
            }

            // //print testing.
            // cout << "Array indices: ";
            // for (int i: faceIdx)
            // {
            //     cout << i << " "; 
            // }
            // cout << endl;

            //could add size check, 1="x/", 2="x//x" or "x/x", 3="x/x/x"
            //x//x returns a x, " " and x. so check size and check idx 1.
            //should run three times and create three triangles. 
            //size should be 9. 
            // for (int z = 0; z < size(faceIdx); z+=3) 
            // {
            //     //grabs v/vn/vt lines from vertex_vec based of faceIdx, and respective vector.
            //     // Triangle temp_tri = Triangle{Vector3{raw_vec.at(faceIdx[z])},
            //     //                              Vector3{raw_vec.at(faceIdx[z + 1])}, 
            //     //                              Vector3{raw_vec.at(faceIdx[z + 2])}};

            //     //v, vt, vn 
            //     Triangle temp_tri = Triangle{Vector3{vertex_vec.at(faceIdx[z])},
            //                                  Vector3{vtext_vec.at(faceIdx[z + 1])}, 
            //                                  Vector3{vnorm_vec.at(faceIdx[z + 2])}};

                

            //     //print testing.
            //     //cout << temp_tri;

            //     //saves triangle into triangle_vec vector.
            //     triangle_vec.push_back(temp_tri);

            // }

            //grabs only the vertex info from the 3 faceIdx/vertic values.
            Triangle temp_tri = Triangle{Vector3{vertex_vec.at(faceIdx[0])},
                                        Vector3{vertex_vec.at(faceIdx[3])}, 
                                        Vector3{vertex_vec.at(faceIdx[6])}};
                                             
            triangle_vec.push_back(temp_tri);

            //for cleaner output.
            //cout << "##########" << endl;

        } else 
        {
            //is a junk value, break? go to next value???
            //cout << "Ignored line: " << lineType << endl;

            //for cleaner output.
            //cout << "##########" << endl;

            //contine to next iteration in loop.
            continue;
        }
    } 
    //cout << "## does this get reached? ##" << endl;
    //return normal struct. 
    return triangle_vec;
}

vector<float> object_paser_matrix(const string& file_name) 
{
    //run through struct and create a array. 
    //every 9 values is the triangle, how are rows/cols arranged.
    vector<float> matrix_tri_vec = {};

    //contains traingle data to translate.
    vector<Triangle> temp = object_parser(file_name);

    //loop that grabs a triangle at a time and translates it to normal float values.
    for(int i = 0; i < temp.size() - 1; i++) 
    {
        //is opengl row or colunm major?
        Triangle temp_tri = temp.at(i);
        matrix_tri_vec[0 + i] = temp_tri.one.x;//0
        matrix_tri_vec[1 + i] = temp_tri.one.y;//1
        matrix_tri_vec[2 + i] = temp_tri.one.z;//2
        //zero3
        matrix_tri_vec[4 + i] = temp_tri.two.x;//0
        matrix_tri_vec[5 + i] = temp_tri.two.y;//1
        matrix_tri_vec[6 + i] = temp_tri.two.z;//2
        //zero7
        matrix_tri_vec[8 + i] = temp_tri.three.x;//0
        matrix_tri_vec[9 + i] = temp_tri.three.y;//1
        matrix_tri_vec[10 + i] = temp_tri.three.z;//2
        //zero11
        //??12
        //??13
        //??14
        //??15
    }

    return matrix_tri_vec;
}
