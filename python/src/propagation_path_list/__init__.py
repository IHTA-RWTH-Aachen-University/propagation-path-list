from pathlib import Path
from typing import (Annotated, Any, Dict, List, Literal, Optional, Tuple, Type,
                    TypeVar, Union)

import cbor2
from annotated_types import Len
from pydantic import BaseModel, Field
from pydantic_yaml import parse_yaml_file_as, to_yaml_file
from strenum import StrEnum

T = TypeVar("T", bound=BaseModel)


Vector = Annotated[List[float], Len(min_length=3, max_length=3)]
Quaternion = Annotated[List[float], Len(min_length=4, max_length=4)]
MagnitudeSpectra = Annotated[List[float], Len(min_length=31, max_length=31)]
PathList = List["PropagationPath"]


class PropagationPath(BaseModel):
    """
    Container of PropagationAnchors representing a propagation path.
    """

    identifier: str
    """
    Identifier of the propagation path.

    This could be the name of the path, or a unique identifier.
    For example a path with a source and a receiver might be called "S-R" for source to receiver.
    """
    propagation_anchors: List[
        Annotated[
            Union[
                "Source",
                "Receiver",
                "SpecularReflection",
                "EdgeDiffraction",
                "Inhomogeneity",
                "PropagationAnchorBase",
            ],
            Field(discriminator="type"),
        ]
    ]
    """
    List of propagation anchors

    This list contains the propagation anchors that make up the propagation path.
    """


class PropagationAnchorBase(BaseModel):
    """
    Base class for all propagation anchors
    """

    interaction_point: "Vector"
    """
    Interaction point of the propagation anchor.

    This is the point in space where the propagation anchor interacts with the environment.
    For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
    """
    type: Literal["PropagationAnchorBase"] = "PropagationAnchorBase"
    """
    Discriminator field
    """


class Source(PropagationAnchorBase):
    """
    Source anchor

    The source anchor is a point in space where sound is emitted.
    It is assumed to be a point source, i.e. it has no spatial extent.
    """

    name: str
    """
    Name of the receiver
    """
    directivity_id: Optional[str] = None
    """
    Identifier of the directivity pattern

    This is the identifier of the directivity pattern that is used by the receiver.
    Currently, the directivity pattern is not part of the data model, but it is assumed that the directivity pattern is stored on disk and is loaded separately.

    Todo:
        The directivities might be added to the data model as well.
    """
    orientation: Optional["Quaternion"] = None
    """
    Orientation of the source, defined as a quaternion
    """
    sound_power_W: Optional[float] = None
    """
    Sound power of the source in Watts
    """
    type: Literal["Source"] = "Source"
    """
    Discriminator field
    """


class Receiver(PropagationAnchorBase):
    """
    Receiver anchor

    The receiver anchor is a point in space where sound is received.
    It is assumed to be a point receiver, i.e. it has no spatial extent.
    """

    name: str
    """
    Name of the receiver
    """
    directivity_id: Optional[str] = None
    """
    Identifier of the directivity pattern

    This is the identifier of the directivity pattern that is used by the receiver.
    Currently, the directivity pattern is not part of the data model, but it is assumed that the directivity pattern is stored on disk and is loaded separately.

    Todo:
        The directivities might be added to the data model as well.
    """
    orientation: Optional["Quaternion"] = None
    """
    Orientation of the source, defined as a quaternion
    """
    type: Literal["Receiver"] = "Receiver"
    """
    Discriminator field
    """


class SpecularReflection(PropagationAnchorBase):
    """
    Specular reflection anchor

    The specular reflection anchor is a point in space where sound is reflected from a surface.
    The reflection is assumed to be specular, i.e. the angle of incidence is equal to the angle of reflection.
    """

    polygon_id: int
    """
    Identifier of the polygon that is reflected from
    """
    material_id: Optional[str] = None
    """
    Identifier of the material

    This identifier is used to reference the material in the material database.
    """
    face_normal: Optional["Vector"] = None
    """
    Normal of the polygon face
    """
    type: Literal["SpecularReflection"] = "SpecularReflection"
    """
    Discriminator field
    """


class EdgeDiffraction(PropagationAnchorBase):
    """
    Edge diffraction anchor

    The edge diffraction anchor is a point in space where sound is diffracted around an edge.
    The diffraction is assumed to be caused by a wedge-shaped edge.

    The main wedge face is defined to be the face that is illuminated by the previous propagation anchor.

    Todo:
        Do we separate outer and inner edge diffraction?
    """

    main_wedge_face_id: int
    """
    Identifier of the main wedge polygon
    """
    opposite_wedge_face_id: int
    """
    Identifier of the opposite wedge polygon
    """
    vertex_start: Optional["Vector"] = None
    """
    Start vertex of the wedges edge
    """
    vertex_end: Optional["Vector"] = None
    """
    End vertex of the wedges edge
    """
    main_wedge_face_normal: "Vector"
    """
    Normal of the main wedge polygon face
    """
    opposite_wedge_face_normal: "Vector"
    """
    Normal of the opposite wedge polygon face
    """
    main_wedge_face_material_id: Optional[str] = None
    """
    Identifier of the material of the main wedge face
    """
    opposite_wedge_face_material_id: Optional[str] = None
    """
    Identifier of the material of the opposite wedge face
    """
    type: Literal["EdgeDiffraction"] = "EdgeDiffraction"
    """
    Discriminator field
    """


class Inhomogeneity(PropagationAnchorBase):
    """
    Inhomogeneity anchor

    This serves both as the base class for all inhomogeneity types and as a generic inhomogeneity anchor.
    """

    wavefront_normal: "Vector"
    """
    Normal of the wavefront
    """
    time_stamp: float
    """
    Time stamp of the inhomogeneity
    """
    type: Literal["Inhomogeneity"] = "Inhomogeneity"
    """
    Discriminator field
    """


class InhomogeneitySource(Source):
    """
    Inhomogeneity anchor extension for a source
    """

    wavefront_normal: "Vector"
    """
    Normal of the wavefront
    """
    time_stamp: float
    """
    Time stamp of the inhomogeneity
    """
    type: Literal["InhomogeneitySource"] = "InhomogeneitySource"
    """
    Discriminator field
    """


class InhomogeneityReceiver(Receiver):
    """
    Inhomogeneity anchor extension for a receiver

    Since the distance law does not apply to inhomogeneous media, the spreading loss of the path is stored in the inhomogeneity receiver.
    """

    wavefront_normal: "Vector"
    """
    Normal of the wavefront
    """
    time_stamp: float
    """
    Time stamp of the inhomogeneity
    """
    spreading_loss_db: float
    """
    Spreading loss in dB
    """
    type: Literal["InhomogeneityReceiver"] = "InhomogeneityReceiver"
    """
    Discriminator field
    """


class InhomogeneitySpecularReflection(SpecularReflection):
    """
    Inhomogeneity anchor extension for a specular reflection
    """

    wavefront_normal: "Vector"
    """
    Normal of the wavefront
    """
    time_stamp: float
    """
    Time stamp of the inhomogeneity
    """
    type: Literal["InhomogeneitySpecularReflection"] = "InhomogeneitySpecularReflection"
    """
    Discriminator field
    """


class MaterialBase(BaseModel):
    """
    Base class for all acoustic materials that can be stored in the `material_database`
    """

    type: Literal["MaterialBase"] = "MaterialBase"
    """
    Discriminator field
    """


class ScalarMaterial(MaterialBase):
    """
    Acoustic material with scalar absorption and scattering coefficients
    """

    absorption: float
    """
    Absorption coefficient, defined for the 1/3 octave band center frequencies
    """
    scattering: Optional[float] = None
    """
    Scattering coefficient, defined for the 1/3 octave band center frequencies
    """
    type: Literal["ScalarMaterial"] = "ScalarMaterial"
    """
    Discriminator field
    """


class ThirdOctaveMaterial(MaterialBase):
    """
    Acoustic material with frequency-dependent absorption and scattering coefficients.

    The absorption and scattering coefficients are stored as magnitude spectra, which are defined for the 1/3 octave band center frequencies.
    """

    absorption: "MagnitudeSpectra"
    """
    Absorption coefficient, defined for the 1/3 octave band center frequencies
    """
    scattering: Optional["MagnitudeSpectra"] = None
    """
    Scattering coefficient, defined for the 1/3 octave band center frequencies
    """
    impedance_real: Optional["MagnitudeSpectra"] = None
    """
    Real part of the material impedance, defined for the 1/3 octave band center frequencies, optional
    """
    impedance_imag: Optional["MagnitudeSpectra"] = None
    """
    Imaginary part of the material impedance, defined for the 1/3 octave band center frequencies, optional
    """
    type: Literal["ThirdOctaveMaterial"] = "ThirdOctaveMaterial"
    """
    Discriminator field
    """


class PropagationPathList(BaseModel):
    """
    Top-level data structure for the propagation path list

    The propagation path list contains a list of propagation paths, which in turn contain a list of propagation anchors.
    The propagation anchors can be of type
    - Source
    - Receiver
    - SpecularReflection
    - EdgeDiffraction
    - Inhomogeneity
    - InhomogeneitySource
    - InhomogeneityReceiver
    - InhomogeneitySpecularReflection

    The propagation path list also contains a material database, which is a dictionary of materials that can be referenced by the propagation anchors.
    The material database is optional, and can be used to store materials that are used by the propagation anchors.
    The material database is a dictionary of materials, where the key is the material identifier and the value is the material itself.
    """

    propagation_paths: Optional["PathList"] = None
    """
    List of propagation paths
    """
    dynamic_propagation_paths: Optional[List["PathList"]] = None
    """
    List of dynamic propagation paths
    """
    material_database: Optional[
        Dict[
            str,
            Annotated[
                Union["ScalarMaterial", "ThirdOctaveMaterial", "MaterialBase"],
                Field(discriminator="type"),
            ],
        ]
    ] = None
    """
    Optional material database storing MaterialBase objects
    """


PropagationPath.model_rebuild()
PropagationAnchorBase.model_rebuild()
Source.model_rebuild()
Receiver.model_rebuild()
SpecularReflection.model_rebuild()
EdgeDiffraction.model_rebuild()
Inhomogeneity.model_rebuild()
InhomogeneitySource.model_rebuild()
InhomogeneityReceiver.model_rebuild()
InhomogeneitySpecularReflection.model_rebuild()
MaterialBase.model_rebuild()
ScalarMaterial.model_rebuild()
ThirdOctaveMaterial.model_rebuild()
PropagationPathList.model_rebuild()


def load(model_type: Type[T], file: Union[Path, str]) -> T:
    """
    Load a model from a file.

    This function loads a file from the file system and tries to parse it as a given type.

    Args:
        model_type: The type of the model to load.
        file: The file to load the model from.

    Returns:
        An instance of the model type.

    Raises:
        FileNotFoundError: If the file does not exist.
        ValueError: If the file extension is not supported.
    """
    if isinstance(file, str):
        file = Path(file).resolve()
    elif isinstance(file, Path):
        file = file.resolve()
    else:
        msg = f"Expected Path or str, but got {file!r}"
        raise TypeError(msg)

    if not file.exists():
        msg = f"File {file} does not exist"
        raise FileNotFoundError(msg)

    if file.suffix == ".yaml":
        return parse_yaml_file_as(model_type, file)
    elif file.suffix == ".json":
        json_string = file.read_text()
        return model_type.model_validate_json(json_string)
    elif file.suffix == ".cbor":
        with file.open("rb") as f:
            data = cbor2.load(f)
        return model_type.model_validate(data)
    else:
        raise ValueError(f"Unsupported file extension {file.suffix}")


def save(file: Union[Path, str], model: BaseModel):
    """
    Save a model to a file.

    This function saves a data structure to the file system.

    Args:
        file: The file to save the model to.
        model: The model to save.

    Raises:
        TypeError: If the file argument is not a Path, str, or stream.
        ValueError: If the file extension is not supported.
    """
    if isinstance(file, str):  # local path to file
        file = Path(file).resolve()
    elif isinstance(file, Path):
        file = file.resolve()
    else:
        raise TypeError(f"Expected Path, str, or stream, but got {file!r}")

    if file.suffix == ".yaml":
        to_yaml_file(file, model)
    elif file.suffix == ".json":
        json_string = model.model_dump_json(indent=4)
        file.write_text(json_string)
    elif file.suffix == ".cbor":
        with file.open("wb") as f:
            cbor2.dump(model.model_dump(), f)
    else:
        raise ValueError(f"Unsupported file extension {file.suffix}")
