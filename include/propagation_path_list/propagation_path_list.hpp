/**
 * \file propagation_path_list.hpp
 * \brief Automatically generated using poly-scribe-code-gen.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright (c) 2026-present Pascal Palenda
 * Distributed under the Apache License 2.0 licence.
 */

#pragma once

#include <poly-scribe/poly-scribe.hpp>

// NOLINTBEGIN

namespace propagation_path_list {

    // Forward declarations
    struct PropagationPath;
    struct PropagationAnchorBase;
    struct Source;
    struct Receiver;
    struct SpecularReflection;
    struct EdgeDiffraction;
    struct Inhomogeneity;
    struct InhomogeneitySource;
    struct InhomogeneityReceiver;
    struct InhomogeneitySpecularReflection;
    struct MaterialBase;
    struct ScalarMaterial;
    struct ThirdOctaveMaterial;
    struct PropagationPathList;


    using Vector = std::array<double, 3>;
    using Quaternion = std::array<double, 4>;
    using MagnitudeSpectra = std::array<double, 31>;
    using PathList = std::vector<PropagationPath>;

    using PropagationAnchorBase_t = rfl::TaggedUnion<"type", PropagationAnchorBase, Source, Receiver, SpecularReflection, EdgeDiffraction, Inhomogeneity, InhomogeneitySource, InhomogeneityReceiver, InhomogeneitySpecularReflection>;
    using Source_t = rfl::TaggedUnion<"type", Source, InhomogeneitySource>;
    using Receiver_t = rfl::TaggedUnion<"type", Receiver, InhomogeneityReceiver>;
    using SpecularReflection_t = rfl::TaggedUnion<"type", SpecularReflection, InhomogeneitySpecularReflection>;
    using MaterialBase_t = rfl::TaggedUnion<"type", MaterialBase, ScalarMaterial, ThirdOctaveMaterial>;

    ///
    /// \brief Container of PropagationAnchors representing a propagation path.
    ///
    struct PropagationPath {
        ///
        /// \brief Identifier of the propagation path.
        ///
        /// This could be the name of the path, or a unique identifier.
        /// For example a path with a source and a receiver might be called "S-R" for source to receiver.
        ///
        std::string identifier;
        ///
        /// \brief List of propagation anchors
        ///
        /// This list contains the propagation anchors that make up the propagation path.
        ///
        std::vector<PropagationAnchorBase_t> propagation_anchors;
    };

    ///
    /// \brief Base class for all propagation anchors
    ///
    struct PropagationAnchorBase {
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Source anchor
    ///
    /// The source anchor is a point in space where sound is emitted.
    /// It is assumed to be a point source, i.e. it has no spatial extent.
    ///
    struct Source {
        // Inherited from PropagationAnchorBase
        ///
        /// \brief Name of the receiver
        ///
        std::string name;
        ///
        /// \brief Identifier of the directivity pattern
        ///
        /// This is the identifier of the directivity pattern that is used by the receiver.
        /// Currently, the directivity pattern is not part of the data model, but it is assumed that the directivity pattern is stored on disk and is loaded separately.
        /// 
        /// Todo:
        ///     The directivities might be added to the data model as well.
        ///
        std::optional<std::string> directivity_id;
        ///
        /// \brief Orientation of the source, defined as a quaternion
        ///
        std::optional<Quaternion> orientation;
        ///
        /// \brief Sound power of the source in Watts
        ///
        std::optional<float> sound_power_W;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Receiver anchor
    ///
    /// The receiver anchor is a point in space where sound is received.
    /// It is assumed to be a point receiver, i.e. it has no spatial extent.
    ///
    struct Receiver {
        // Inherited from PropagationAnchorBase
        ///
        /// \brief Name of the receiver
        ///
        std::string name;
        ///
        /// \brief Identifier of the directivity pattern
        ///
        /// This is the identifier of the directivity pattern that is used by the receiver.
        /// Currently, the directivity pattern is not part of the data model, but it is assumed that the directivity pattern is stored on disk and is loaded separately.
        /// 
        /// Todo:
        ///     The directivities might be added to the data model as well.
        ///
        std::optional<std::string> directivity_id;
        ///
        /// \brief Orientation of the source, defined as a quaternion
        ///
        std::optional<Quaternion> orientation;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Specular reflection anchor
    ///
    /// The specular reflection anchor is a point in space where sound is reflected from a surface.
    /// The reflection is assumed to be specular, i.e. the angle of incidence is equal to the angle of reflection.
    ///
    struct SpecularReflection {
        // Inherited from PropagationAnchorBase
        ///
        /// \brief Identifier of the polygon that is reflected from
        ///
        long polygon_id;
        ///
        /// \brief Identifier of the material
        ///
        /// This identifier is used to reference the material in the material database.
        ///
        std::optional<std::string> material_id;
        ///
        /// \brief Normal of the polygon face
        ///
        std::optional<Vector> face_normal;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Edge diffraction anchor
    ///
    /// The edge diffraction anchor is a point in space where sound is diffracted around an edge.
    /// The diffraction is assumed to be caused by a wedge-shaped edge.
    /// 
    /// The main wedge face is defined to be the face that is illuminated by the previous propagation anchor.
    /// 
    /// Todo:
    ///     Do we separate outer and inner edge diffraction?
    ///
    struct EdgeDiffraction {
        // Inherited from PropagationAnchorBase
        ///
        /// \brief Identifier of the main wedge polygon
        ///
        long main_wedge_face_id;
        ///
        /// \brief Identifier of the opposite wedge polygon
        ///
        long opposite_wedge_face_id;
        ///
        /// \brief Start vertex of the wedges edge
        ///
        std::optional<Vector> vertex_start;
        ///
        /// \brief End vertex of the wedges edge
        ///
        std::optional<Vector> vertex_end;
        ///
        /// \brief Normal of the main wedge polygon face
        ///
        Vector main_wedge_face_normal;
        ///
        /// \brief Normal of the opposite wedge polygon face
        ///
        Vector opposite_wedge_face_normal;
        ///
        /// \brief Identifier of the material of the main wedge face
        ///
        std::optional<std::string> main_wedge_face_material_id;
        ///
        /// \brief Identifier of the material of the opposite wedge face
        ///
        std::optional<std::string> opposite_wedge_face_material_id;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Inhomogeneity anchor
    ///
    /// This serves both as the base class for all inhomogeneity types and as a generic inhomogeneity anchor.
    ///
    struct Inhomogeneity {
        // Inherited from PropagationAnchorBase
        ///
        /// \brief Normal of the wavefront
        ///
        Vector wavefront_normal;
        ///
        /// \brief Time stamp of the inhomogeneity
        ///
        double time_stamp;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Inhomogeneity anchor extension for a source
    ///
    struct InhomogeneitySource {
        // Inherited from Source
        ///
        /// \brief Normal of the wavefront
        ///
        Vector wavefront_normal;
        ///
        /// \brief Time stamp of the inhomogeneity
        ///
        double time_stamp;
        ///
        /// \brief Name of the receiver
        ///
        std::string name;
        ///
        /// \brief Identifier of the directivity pattern
        ///
        /// This is the identifier of the directivity pattern that is used by the receiver.
        /// Currently, the directivity pattern is not part of the data model, but it is assumed that the directivity pattern is stored on disk and is loaded separately.
        /// 
        /// Todo:
        ///     The directivities might be added to the data model as well.
        ///
        std::optional<std::string> directivity_id;
        ///
        /// \brief Orientation of the source, defined as a quaternion
        ///
        std::optional<Quaternion> orientation;
        ///
        /// \brief Sound power of the source in Watts
        ///
        std::optional<float> sound_power_W;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Inhomogeneity anchor extension for a receiver
    ///
    /// Since the distance law does not apply to inhomogeneous media, the spreading loss of the path is stored in the inhomogeneity receiver.
    ///
    struct InhomogeneityReceiver {
        // Inherited from Receiver
        ///
        /// \brief Normal of the wavefront
        ///
        Vector wavefront_normal;
        ///
        /// \brief Time stamp of the inhomogeneity
        ///
        double time_stamp;
        ///
        /// \brief Spreading loss in dB
        ///
        double spreading_loss_db;
        ///
        /// \brief Name of the receiver
        ///
        std::string name;
        ///
        /// \brief Identifier of the directivity pattern
        ///
        /// This is the identifier of the directivity pattern that is used by the receiver.
        /// Currently, the directivity pattern is not part of the data model, but it is assumed that the directivity pattern is stored on disk and is loaded separately.
        /// 
        /// Todo:
        ///     The directivities might be added to the data model as well.
        ///
        std::optional<std::string> directivity_id;
        ///
        /// \brief Orientation of the source, defined as a quaternion
        ///
        std::optional<Quaternion> orientation;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Inhomogeneity anchor extension for a specular reflection
    ///
    struct InhomogeneitySpecularReflection {
        // Inherited from SpecularReflection
        ///
        /// \brief Normal of the wavefront
        ///
        Vector wavefront_normal;
        ///
        /// \brief Time stamp of the inhomogeneity
        ///
        double time_stamp;
        ///
        /// \brief Identifier of the polygon that is reflected from
        ///
        long polygon_id;
        ///
        /// \brief Identifier of the material
        ///
        /// This identifier is used to reference the material in the material database.
        ///
        std::optional<std::string> material_id;
        ///
        /// \brief Normal of the polygon face
        ///
        std::optional<Vector> face_normal;
        ///
        /// \brief Interaction point of the propagation anchor.
        ///
        /// This is the point in space where the propagation anchor interacts with the environment.
        /// For example, for a source this could be the point where the sound is emitted, and for a receiver this could be the point where the sound is received.
        ///
        Vector interaction_point;
    };

    ///
    /// \brief Base class for all acoustic materials that can be stored in the `material_database`
    ///
    struct MaterialBase {
    };

    ///
    /// \brief Acoustic material with scalar absorption and scattering coefficients
    ///
    struct ScalarMaterial {
        // Inherited from MaterialBase
        ///
        /// \brief Absorption coefficient, defined for the 1/3 octave band center frequencies
        ///
        double absorption;
        ///
        /// \brief Scattering coefficient, defined for the 1/3 octave band center frequencies
        ///
        std::optional<double> scattering;
    };

    ///
    /// \brief Acoustic material with frequency-dependent absorption and scattering coefficients.
    ///
    /// The absorption and scattering coefficients are stored as magnitude spectra, which are defined for the 1/3 octave band center frequencies.
    ///
    struct ThirdOctaveMaterial {
        // Inherited from MaterialBase
        ///
        /// \brief Absorption coefficient, defined for the 1/3 octave band center frequencies
        ///
        MagnitudeSpectra absorption;
        ///
        /// \brief Scattering coefficient, defined for the 1/3 octave band center frequencies
        ///
        std::optional<MagnitudeSpectra> scattering;
        ///
        /// \brief Real part of the material impedance, defined for the 1/3 octave band center frequencies, optional
        ///
        std::optional<MagnitudeSpectra> impedance_real;
        ///
        /// \brief Imaginary part of the material impedance, defined for the 1/3 octave band center frequencies, optional
        ///
        std::optional<MagnitudeSpectra> impedance_imag;
    };

    ///
    /// \brief Top-level data structure for the propagation path list
    ///
    /// The propagation path list contains a list of propagation paths, which in turn contain a list of propagation anchors.
    /// The propagation anchors can be of type
    /// - Source
    /// - Receiver
    /// - SpecularReflection
    /// - EdgeDiffraction
    /// - Inhomogeneity
    /// - InhomogeneitySource
    /// - InhomogeneityReceiver
    /// - InhomogeneitySpecularReflection
    /// 
    /// The propagation path list also contains a material database, which is a dictionary of materials that can be referenced by the propagation anchors.
    /// The material database is optional, and can be used to store materials that are used by the propagation anchors.
    /// The material database is a dictionary of materials, where the key is the material identifier and the value is the material itself.
    ///
    struct PropagationPathList {
        ///
        /// \brief List of propagation paths
        ///
        std::optional<PathList> propagation_paths;
        ///
        /// \brief List of dynamic propagation paths
        ///
        std::optional<std::vector<PathList>> dynamic_propagation_paths;
        ///
        /// \brief Optional material database storing MaterialBase objects
        ///
        std::optional<std::unordered_map<std::string, MaterialBase_t>> material_database;
    };

}  // namespace propagation_path_list

// NOLINTEND