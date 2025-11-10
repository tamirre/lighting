#version 330

in vec2 fragTexCoord;
out vec4 finalColor;

uniform sampler2D texture0;

void main()
{
    vec3 color = texture(texture0, fragTexCoord).rgb;

    float brightness = max(max(color.r, color.g), color.b);
    float bloomAmount = step(0.7, brightness); // threshold

    vec3 blur =
        texture(texture0, fragTexCoord + vec2(-0.002, 0.0)).rgb +
        texture(texture0, fragTexCoord + vec2(+0.002, 0.0)).rgb +
        texture(texture0, fragTexCoord + vec2(0.0, -0.002)).rgb +
        texture(texture0, fragTexCoord + vec2(0.0, +0.002)).rgb;

    blur *= 0.25 * bloomAmount;
    finalColor = vec4(color + blur * 0.8, 1.0);
}

