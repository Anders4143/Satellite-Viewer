# coordinate system notes

## different coordinates systems
- Local space (or Object space)
- World space
- View space (or Eye space)
- Clip space
- Screen space

The global picture 
- model, view and projection matrix 
coordsinates start in local space as local coordinates that are then 
processed to world coordinates, view coordinates, clip coordinates and 
then eventually end up as screen coordinate 

1. Local coors are the coords fo your object relative to its local origins
2. then local coords are transformed into world-space coords. world space 
coods are relative to a global origin
3. world coordinates are then transormed into view-space coords. This is done 
in such a way that each coordinate is seem form the cameras pov
4. coords in the view space are projected to clip coordinates. clip coords are 
process form -1.0 to 1.0 and retermince which vertices end up on screen
5. clip coords are then transformed to screen coords in a preccos called 
viewport transform that transform coords form -1.0 to 1.0 to the coords range 
defined by glViewport

## Local Space
Local space is the coordinate space that is local to your object. (the object 
as it was modeled). has origin in 3d space of (0, 0, 0)

## World space
if all objects were imported to the application dierctly they would be 
possititioned inside each other at the world origin of (0, 0, 0). The 
coordinates in world space are ghe coordinates of the vertices relative 
to a (game) world. 
The coordinates of your object are tranformed from local to world space; this 
is accomplished with the model matrix

## View space
The view space is what people refer to as the camera of OpenGL (it is often called the camera 
or eye space). A result of tranforming your world space coords to coords that are infront of the 
users view. this is accompished with a combination of translations and rotations that are stoed in the 
view matrix (discussed in the next chapter).

## Clip space
at the end of each vertex shader run, opeGL expects the coordinates to within a specific range and 
any coordiantes that fall outside of the range will be clipped. Coords that are clipped are discarded. 

since specigfyin all cisible coords to be withing the range -1.0, 1.0 isnt really intuitive we 
specify our own coordinates set to work in and covert those back to NDC as OpenGL expects them 

to transform vertex coordingates form view to clip-space we define a prejection matrix that 
specifies the range of coords e.g. -1000 and 1000 in each dimension. The projeection matric then 
coverts coords within the specified trange to normalized device coords (-1.0, 1.0). all coord outside the range will not be mapped between -1.0 and 1.0 and therefore are clipped. 

The viewing box the projection matrix reates is called a frustrum and each coord that ends up 
on the frustrum will end up on the user's screen. the total proes to vonvert coordinates wihtin a 
specififed rang to NDC can be mapped to 2D view-space coords is called prjection sinc ethe projection 
matrix prjects 3D coordinates to 2D normalized device coords 

once all vertices are transformed into clip space a perspective division is perform wher we divide the x, y and z components of the position vecotrs by the vector's homogeneous w component; this is what transforms the 4D clip space coords to 3D normalized device coords and is performed automatically at 
the end of the vertex shader. 

the projection matrix to transform view coords to clip coords takes two different forms. 
orthographic projection matrix or a ppersective prjection matrix.

### Orthographic projection
An orthographic projection matric define a cube-liek grustrum box that deefines the clipping space where each vertex outside the box is clipped. when making an orthographic projection matrix we specify the width, height and length of the visidble frustrum. 
The frustrum defiens the visible coordinates and is specifid by a width, a height and a near and far plane, any coordinates in from of the near plane is cliiped and the same appplies to coordinates 
behind the far plane. the ortho frrustrum directly maps all corodinates inside the frustrum to nomalized device coordiates without any sside effects since it wont touch the w component. 

to create an orthographic projection matrix we use GLM's build in funciton glm::ortho
- e.g. glm::ortho(0.0f, 800.0f, 0.0f, 600.0f, 0.1f, 100.0f);
The 1st and 2nd params specify the left and right coords of the frustrum and the 3rd and 4th 
parameter specify the bottom and top part of the frustrum. With those 4 we defined the near and far 
planes and th 5th and 6th define the distances betwen the near and far plane. this specific projection 
matrix transforms the all coordinates between these x, y and z range values to nomrlaized device coords

the orthographic projection matrix driectly maps coordinates to the 2D plane that is you screen, but 
in reality a direct projection produces unrealistice resuls since the projctino doesnt take perspective 
into account. The perspective projection matrix fixes this

### Perspective projection
the effect of object showing up smaller as they get farther away is perspective. This is what
perspective projection tries to mimic. It does this using the perspective projection matrix. The 
projcetion matric maps a given frustrum range to clip space, but also manipulates the w value of 
each verte coordinate in such a way that the further awau a vertex coordinate is from the view, the 
higher the w component becomes. once the coords are transforme dinto clip space they are in the 
range -w to w (outside this range is clipped). OpenGL requires visible coords to fall between -1.0 and 
1.0 as the final vertex shader output, thus once the coords are in clip space, perspective division 
is applied to the clip space coordinates: 
- out = (x/w, y/w , z/w) 
each component of the vtex coord is divided by its w component giving small vertex coordinates the 
further away a vertex is from the viewer. the resulting coords are then in normalize device space. 
 
Article link: https://www.songho.ca/opengl/gl_projectionmatrix.html
 
A perspective projeciton matrix can be created in GLM as follows:
- glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)width/(float)heigh, 0.1f, 100.0f);
glm::perspective creats a large frustrum that defines the visible space, anythin outside the 
frustrum will not end up in the clip space volume and will become clippes. 
- the 1st param defines the fov values and sets how lare the viewspace is. for a realistic view the 
values is usually set to 45 degrees.
- the 2nd parameter sets the aspect ration which is calculate by dividing the viewporst width by 
its height
- the 3rd and 4th parameters set the near and far plane of the frustrum. usually set to 0.1 for near 
and 100.0. all vertices between the near and far plane will be rendered

## PUtting it together 
We create a transformation matrix for each of the mentioned steps: model, view and projection matrix. 
A vertex coordinateis then transformed to clip coordinates as follows:
- *: dot
- V_clip = M_projection * M_view * M_model * V_local
Note the order of matrix multiplicaiton is reveresed (remember that we ned to read matrix multiplication form right to left). the reuslting verteix should then be assinged to gl_position in the 
vertex shader and OpenGL wil lthen automatically perform perspective division and clipping.