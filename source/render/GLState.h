#pragma once

// Copied from vectrix (github.com/stoatworks-labs/vectrix, MIT, Stoatworks Labs)
// on 2026-09-21, renamed into the astable namespace and otherwise unchanged
// except where a comment below says so. The renderer is the same author's
// energy-conserving beam model; see ATTRIBUTIONS.md and AGENTS.md.
//
// Changed here: SavedGLState puts back everything the renderer touches, not
// only blend and viewport. See the note inside it.
#include <FFGLSDK.h>

namespace astable
{
/**
    The GL state this plugin changes, captured so it can be put back.

    Lifted from `resolume-scopes`' `Scopes.cpp` unchanged, because the
    requirement is unchanged: FFGL requires the context to be returned in a
    default state, and Resolume renders the rest of the composition with
    whatever it finds. A plugin that leaves additive blending on is a plugin
    that makes the *next* effect in the chain look broken, which is where the
    bug report will come from.

    `ScopedGLState` is the only addition. The renderer has several early
    returns -- a buffer that would not allocate, a shader that did not compile,
    a sample count of one -- and every one of them has to put the state back.
    Doing that by hand at each `return` is how one of them ends up missing it.
*/
struct SavedGLState
{
	/// The texture units the renderer binds: 0 and 1 for the face and the
	/// halo, 2 for the clip (or a stand-in) in the glass pass.
	static constexpr int kUnits = 3;

	GLint viewport[ 4 ];
	GLboolean blend;
	GLint blendSrcRGB;
	GLint blendDstRGB;
	GLint blendSrcAlpha;
	GLint blendDstAlpha;
	GLboolean programPointSize;

	//astable: everything else the renderer touches, put back as it was found
	//rather than to zero. The SDK's Scoped* bindings and quad.Draw() all leave
	//0 behind, and ScopeBuffer::ClearTo sets the clear colour -- so before
	//this a host's vertex array, array buffer, program, active unit and unit
	//0-2 textures came back unbound, and its clear colour came back black on
	//every frame that allocated a buffer (`attest --glstate`).
	GLint vertexArray;
	GLint arrayBuffer;
	GLint program;
	GLint activeTexture;
	GLint texture[ kUnits ];
	GLint drawFramebuffer;
	GLint readFramebuffer;
	GLfloat clearColour[ 4 ];

	void Capture()
	{
		glGetIntegerv( GL_VIEWPORT, viewport );
		blend = glIsEnabled( GL_BLEND );
		glGetIntegerv( GL_BLEND_SRC_RGB, &blendSrcRGB );
		glGetIntegerv( GL_BLEND_DST_RGB, &blendDstRGB );
		glGetIntegerv( GL_BLEND_SRC_ALPHA, &blendSrcAlpha );
		glGetIntegerv( GL_BLEND_DST_ALPHA, &blendDstAlpha );
		programPointSize = glIsEnabled( GL_PROGRAM_POINT_SIZE );

		glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &vertexArray );
		glGetIntegerv( GL_ARRAY_BUFFER_BINDING, &arrayBuffer );
		glGetIntegerv( GL_CURRENT_PROGRAM, &program );
		glGetIntegerv( GL_ACTIVE_TEXTURE, &activeTexture );
		for( int u = 0; u < kUnits; ++u )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + u ) );
			glGetIntegerv( GL_TEXTURE_BINDING_2D, &texture[ u ] );
		}
		glActiveTexture( static_cast< GLenum >( activeTexture ) );
		glGetIntegerv( GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer );
		glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer );
		glGetFloatv( GL_COLOR_CLEAR_VALUE, clearColour );
	}

	void Restore() const
	{
		glViewport( viewport[ 0 ], viewport[ 1 ], viewport[ 2 ], viewport[ 3 ] );
		glBlendFuncSeparate( blendSrcRGB, blendDstRGB, blendSrcAlpha, blendDstAlpha );
		if( blend )
			glEnable( GL_BLEND );
		else
			glDisable( GL_BLEND );
		if( programPointSize )
			glEnable( GL_PROGRAM_POINT_SIZE );
		else
			glDisable( GL_PROGRAM_POINT_SIZE );

		glBindVertexArray( static_cast< GLuint >( vertexArray ) );
		glBindBuffer( GL_ARRAY_BUFFER, static_cast< GLuint >( arrayBuffer ) );
		glUseProgram( static_cast< GLuint >( program ) );
		for( int u = 0; u < kUnits; ++u )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + u ) );
			glBindTexture( GL_TEXTURE_2D, static_cast< GLuint >( texture[ u ] ) );
		}
		glActiveTexture( static_cast< GLenum >( activeTexture ) );
		glBindFramebuffer( GL_DRAW_FRAMEBUFFER, static_cast< GLuint >( drawFramebuffer ) );
		glBindFramebuffer( GL_READ_FRAMEBUFFER, static_cast< GLuint >( readFramebuffer ) );
		glClearColor( clearColour[ 0 ], clearColour[ 1 ], clearColour[ 2 ], clearColour[ 3 ] );
	}
};

/// Capture on the way in, restore on the way out, whichever way out it is.
struct ScopedGLState
{
	SavedGLState saved;

	ScopedGLState()
	{
		saved.Capture();
	}
	~ScopedGLState()
	{
		saved.Restore();
	}

	ScopedGLState( const ScopedGLState& ) = delete;
	ScopedGLState& operator=( const ScopedGLState& ) = delete;
};

/// Additive. Everything drawn into the phosphor buffer uses this, so a segment
/// crossing another brightens rather than replacing it -- which is the whole
/// point of depositing energy instead of writing a level.
inline void setAdditiveBlend()
{
	glEnable( GL_BLEND );
	glBlendFunc( GL_ONE, GL_ONE );
}

/// Premultiplied "over", for putting a finished image onto the output.
inline void setOverBlend()
{
	glEnable( GL_BLEND );
	glBlendFunc( GL_ONE, GL_ONE_MINUS_SRC_ALPHA );
}

} // namespace astable
