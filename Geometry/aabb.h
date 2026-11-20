struct AABBCluster
{
    float mins_x[8];
    float mins_y[8];
    float mins_z[8];
    float maxs_x[8];
    float maxs_y[8];
    float maxs_z[8];
};

static_assert(sizeof(AABBCluster) == 8 * 6 * sizeof(float));