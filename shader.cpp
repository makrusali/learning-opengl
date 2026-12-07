struct Shader {
    GLuint program_id;
};


Shader create_shader(const char *vertex_path, const char *fragment_path) {
    Shader s = {};
    File_Result vertex_source = read_entire_file(vertex_path);
    if (!vertex_source.is_valid) {
        fprintf(stderr, "ERROR: failed to read vertex_source: %s\n", vertex_path);
        return s;
    }

    File_Result fragment_source = read_entire_file(fragment_path);
    if (!fragment_source.is_valid) {
        fprintf(stderr, "ERROR: failed to read fragment_source: %s\n", fragment_path);
        return s;
    }

    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(vertex_shader, 1, &vertex_source.data, &vertex_source.size);
    {
        glCompileShader(vertex_shader);
        int ok;
        char info_log[512];
        glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            glGetShaderInfoLog(vertex_shader, 512, NULL, info_log);
            fprintf(stderr, "ERROR: failed to compile vertex shader: %s\n", info_log);
            return s;
        }
    }

    glShaderSource(fragment_shader, 1, &fragment_source.data, &fragment_source.size);
    {
        glCompileShader(fragment_shader);
        int ok;
        char info_log[512];
        glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            glGetShaderInfoLog(fragment_shader, 512, NULL, info_log);
            fprintf(stderr, "ERROR: failed to compile fragment shader: %s\n", info_log);
            return s;
        }
    }

    s.program_id = glCreateProgram();
    glAttachShader(s.program_id, vertex_shader);
    glAttachShader(s.program_id, fragment_shader);

    glLinkProgram(s.program_id);
    {
        int ok;
        char info_log[512];
        glGetProgramiv(s.program_id, GL_LINK_STATUS, &ok);
        if (!ok) {
            glGetProgramInfoLog(s.program_id, 512, NULL, info_log);
            fprintf(stderr, "ERROR: failed to link program: %s\n", info_log);
            return s;
        }
    }

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    return s;
}

void shader_use(Shader shader) {
    glUseProgram(shader.program_id);
}

void shader_set_float(Shader shader, const char *name, float value) {
    GLint location = glGetUniformLocation(shader.program_id, name);
    glUniform1f(location, value);
}

void shader_set_int(Shader shader, const char *name, int value) {
    GLint location = glGetUniformLocation(shader.program_id, name);
    glUniform1i(location, value);
}
