typedef [Size=3] sequence<double> Vector;
typedef [Size=4] sequence<double> Quaternion;
typedef [Size=31] sequence<double> MagnitudeSpectra;

dictionary MaterialBase
{
};

dictionary ScalarMaterial : MaterialBase
{
    double absorption;
    double scattering;
};

dictionary ThirdOctaveMaterial : MaterialBase
{
    MagnitudeSpectra absorption;
    MagnitudeSpectra scattering;
    MagnitudeSpectra? impedance_real;
    MagnitudeSpectra? impedance_imag;
};

dictionary PropagationPathList
{
    record<ByteString, MaterialBase>? material_database;

    ObservableArray<PropagationPath> propagation_paths;
};

dictionary PropagationPath
{
    string identifier;

    ObservableArray<PropagationAnchorBase> propagation_anchors;
};

dictionary PropagationAnchorBase
{
    string anchor_type;

    Vector interaction_point;
};

dictionary Source : PropagationAnchorBase
{
    string name;

    string directivity_id;

    Quaternion orientation;
};

dictionary Receiver : PropagationAnchorBase
{
    string name;

    string directivity_id;

    Quaternion orientation;
};

dictionary SpecularReflection : PropagationAnchorBase
{
    long polygon_id;

    string material_id;

    Vector face_normal;
};

dictionary OuterEdgeDiffraction : PropagationAnchorBase
{
    long main_wedge_face_id;
    long opposite_wedge_face_id;

    string material_id;

    Vector vertex_start;
    Vector vertex_end;
    Vector main_wedge_face_normal;
    Vector opposite_wedge_face_normal;
};