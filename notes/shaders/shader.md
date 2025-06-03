# shader notes 

### GLSL 
- Shaders are written in a C-like language called GLSL
- shaders always start with a version declaration
    - #version {version number}
- each shader has an entry pint as its main function where we process
its input variables and out put the results

A shader typically has the following structure:

#version version_number  
in type in_variable_name;  
in type in_variable_name;  
  
out type out_variable_name;  
  
uniform type uniform_name;  
  
void main()  
{  
  // process input(s) and do some weird graphics stuff  
  ...  
  // output processed stuff to output variable  
  out_variable_name = weird_stuff_we_processed;  
}  

### Types 
- GLSL has the basic C data types of in, float, double, uint, and bool
- it also has two container types Vectors and Matrices

### Vectors
- a vector is a 2,3 or 4 comopnent container for any of the basics types
    - takes the following form (n represents the number of components)
    - vecn: default vec on n floats (what well be using most of the time)
    - bvecn: vec of n bools
    - uvecn: vec of n uints
    - dvecn: vec od n doubles
- vector components are accessed via vec.x where x is the component onf the vector
    - can use .x, .y, .z, .w to acces the 1st, 2nd, 3rd and 4th components
- glsl allows you to use rgba for colors and stpw for textures

- checkout swizzling in the documentation

### ins and outs
- using ths 'in' and 'out' keyword we can specify inputs and outputs
- used to communicate between shaders
    - if i want to send data from the vertex to the fragments shader. the vertex will have an output variables and the fragments will have an input
    - the vertex shader allways takes and input from the vertex data
        - layout (location = 0) in vec3 aPos;

### uniforms
- pass data from out application (CPU) to the shaders (GPU)
- gloabl varibale and can be accessed from any shader in a shader program
- declared just like ins and outs but used the keyword uniform 
    - i.e. uniform vec4 ourColor;



