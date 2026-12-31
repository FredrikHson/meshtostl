#include "vector.h"
#include <assimp/cimport.h>
#include <assimp/mesh.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <getopt.h>
#include <libgen.h>
#include <linux/limits.h>
#include <sanitizer/lsan_interface.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


void print_help(const struct option* opts)
{
    int i = 0;
    printf("meshtostl\n");

    while(opts[i].name != 0)
    {
        if(strcmp(opts[i].name, "string") == 0)
        {
            printf("\t-%c \"<stringid=string>\" --%s=\"<stringid=string>\"\n",
                   opts[i].val,
                   opts[i].name);
        }
        else
        {
            if(opts[i].has_arg)
            {
                printf("\t-%c <%s> --%s=<%s>\n",
                       opts[i].val,
                       opts[i].name,
                       opts[i].name,
                       opts[i].name);
            }
            else
            {
                printf("\t-%c --%s\n",
                       opts[i].val,
                       opts[i].name);
            }
        }

        i++;
    }
}

char* inputfile = 0;
char* outputfile = 0;
bool forceoverwrite = false;

int handle_options(int argc, char* argv[])
{
    static const struct option longOpts[] =
    {
        { "output", no_argument, 0, 'o' },
        { "help", no_argument, 0, 'h' },
        { "force", no_argument, 0, 'f' },
        { "input", required_argument, 0, 'i' }

    };
    int c;
    int longIndex = 0;

    while((c = getopt_long(argc, argv, "fhi:o:", longOpts, &longIndex)) != -1)
    {
        switch(c)
        {
            case 'f':
                forceoverwrite = true;
                break;

            case 'i':
                inputfile = realpath(optarg, 0);
                break;

            case 'o':
                outputfile = realpath(optarg, 0);

                if(!outputfile)
                {
                    outputfile = strdup(optarg);
                }

                break;

            case 'h':
                print_help(longOpts);
                break;

            default:
                break;
        }
    }

    return 0;
}


typedef struct face
{
    float normal[3];
    float v1[3];
    float v2[3];
    float v3[3];
    uint16_t attrib;
} __attribute__((packed)) stlface;


int convertmesh(char* filename, char* outputfile)
{
    unsigned int flags = aiProcess_Triangulate      |
                         aiProcess_GenNormals |
                         aiProcess_ImproveCacheLocality |
                         aiProcess_SortByPType;
    const struct aiScene* scene = aiImportFile(filename, flags);

    if(!scene)
    {
        fprintf(stderr, "Error Loading %s\n%s\n", filename, aiGetErrorString());
        return -1;
    }

    uint32_t numtri = 0;

    for(int i = 0; i < scene->mNumMeshes; i++)
    {
        struct aiMesh* assmesh = scene->mMeshes[i];
        numtri += assmesh->mNumFaces;
    }

    if (access(outputfile, F_OK) == 0)
    {
        if(!forceoverwrite)
        {
            printf("%s already exists exiting\n", outputfile);
            return -1;
        }
    }

    FILE* out = fopen(outputfile, "wb");

    if(out)
    {
        char header[80] = "created by meshtostl\0";
        fwrite(header, 1, 80, out);
        fwrite(&numtri, sizeof(uint32_t), 1, out);

        for(int i = 0; i < scene->mNumMeshes; i++)
        {
            struct aiMesh* assmesh = scene->mMeshes[i];

            for(int j = 0; j < assmesh->mNumFaces; j++)
            {
                stlface face = {0};
                unsigned int index[3] =
                {
                    assmesh->mFaces[j].mIndices[0],
                    assmesh->mFaces[j].mIndices[1],
                    assmesh->mFaces[j].mIndices[2]
                };
                face.normal[0] = 1.0f;
                face.v1[0] = assmesh->mVertices[index[0]].x;
                face.v1[1] = assmesh->mVertices[index[0]].y;
                face.v1[2] = assmesh->mVertices[index[0]].z;

                face.v2[0] = assmesh->mVertices[index[1]].x;
                face.v2[1] = assmesh->mVertices[index[1]].y;
                face.v2[2] = assmesh->mVertices[index[1]].z;

                face.v3[0] = assmesh->mVertices[index[2]].x;
                face.v3[1] = assmesh->mVertices[index[2]].y;
                face.v3[2] = assmesh->mVertices[index[2]].z;

                vec3 v1 =
                {
                    face.v2[0] - face.v1[0],
                    face.v2[1] - face.v1[1],
                    face.v2[2] - face.v1[2]
                };
                vec3 v2 =
                {
                    face.v3[0] - face.v1[0],
                    face.v3[1] - face.v1[1],
                    face.v3[2] - face.v1[2]
                };
                vec3 normal = vec3normalize(vec3cross(v1, v2));
                face.normal[0] = (float)normal.x;
                face.normal[1] = (float)normal.y;
                face.normal[2] = (float)normal.z;
                fwrite(&face, sizeof(stlface), 1, out);

            }
        }

        fclose(out);
    }

    aiReleaseImport(scene);

    return 0;
}


char* replace_ext(const char* org, const char* new_ext)
{
    char* ext;
    char* tmp = strdup(org);
    ext = strrchr(tmp, '.');

    if(ext)
    {
        *ext = '\0';
    }

    size_t new_size = strlen(tmp) + strlen(new_ext) + 2;
    char* new_name = malloc(new_size);
    sprintf(new_name, "%s.%s", tmp, new_ext);
    free(tmp);
    return new_name;
}

int main(int argc, char* argv[])
{
    handle_options(argc, argv);

    if(inputfile)
    {
        if(!outputfile)
        {
            outputfile = replace_ext(inputfile, "stl");
        }

        convertmesh(inputfile, outputfile);
    }


    if(inputfile)
    {
        free(inputfile);
    }

    if(outputfile)
    {
        free(outputfile);
    }

    return 0;
}
